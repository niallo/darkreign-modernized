#include "save_orders.h"
#include "battle_interaction.h"
// LP64 override for src/save_load_body.cpp (Save_LoadBody).
// Reads and CRC-verifies the LP64 game-state snapshot written by
// save_8ee60.cpp, restores live game state onto the reloaded
// scenario, and runs Dark Reign's standard post-load map/IGI refresh hooks.

#include "game_report.h"
#include "native_save_format.h"
#include "team_data.h"
#include "unit_full.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unordered_map>
#include <vector>

namespace SaveBldg {
#include "building_full.h"
}

namespace {

using namespace NativeSave;

struct EntityIterator {
    unsigned storage[16];
};

} // namespace

extern "C" {
extern unsigned g_saveFlags;
extern unsigned g_gameTick;
extern int g_viewTeam;
extern int g_mapViewX;
extern int g_mapViewY;
extern int g_mapWidth;
extern int g_mapHeight;
extern void **creditTeams;
extern SaveBldg::Building *g_buildingList;

void __fastcall UnitTeamIterator_StartAll(EntityIterator *it);
SquadMember *__fastcall UnitTeamIterator_Next(EntityIterator *it);
void __fastcall Unit_UnlinkTileOccupant(SquadMember *unit);
void __fastcall Unit_LinkTileOccupant(SquadMember *unit);

int __fastcall ReadData(void *file, void *buffer, int size);
int __fastcall CFile_ReadData(void *file, void *buffer, int size);
uint32_t __fastcall BlockChecksum(const void *data, unsigned size);

void __fastcall MapView_JumpToPosition(int x, int y);
void __fastcall MapView_InvalidateTileRect(int x0, int y0, int x1, int y1);
void __fastcall Igievnt_RebuildUnitGroups();

int __fastcall Save_LoadBody(void *in, bool validateOnly) {
    if (!in) {
        return 0;
    }

    uint32_t prefix[3];
    if (ReadData(in, prefix, sizeof(prefix)) != sizeof(prefix)) return 0;
    const auto &[magic, payloadSize, expectedCrc] = prefix;

    if (magic != kLp64SaveMagic || payloadSize < sizeof(SavedCoreHeader) ||
        payloadSize > 16u * 1024u * 1024u) {
        fprintf(stderr, "[lp64-load] invalid LP64 save body magic=0x%08x size=%u\n",
                magic, payloadSize);
        return 0;
    }

    std::vector<unsigned char> payload(payloadSize);
    if (!CFile_ReadData(in, payload.data(), static_cast<int>(payloadSize))) {
        fprintf(stderr, "[lp64-load] failed to read %u bytes\n", payloadSize);
        return 0;
    }

    uint32_t actualCrc = BlockChecksum(payload.data(), payloadSize);
    if (actualCrc != expectedCrc) {
        fprintf(stderr, "[lp64-load] CRC mismatch: expected=0x%08x actual=0x%08x\n",
                expectedCrc, actualCrc);
        return 0;
    }

    SavedCoreHeader hdr;
    memcpy(&hdr, payload.data(), sizeof(hdr));
    if (hdr.magic != kLp64SaveMagic || hdr.version < 1 || hdr.version > kLp64SaveVersion) {
        fprintf(stderr, "[lp64-load] unsupported version=%u\n", hdr.version);
        return 0;
    }

    size_t expectedSize = sizeof(hdr) +
                          static_cast<size_t>(hdr.unitCount) * sizeof(SavedUnitState) +
                          static_cast<size_t>(hdr.buildingCount) * sizeof(SavedBuildingState);
    if (expectedSize > payloadSize || (hdr.version == 1 && expectedSize != payloadSize)) {
        fprintf(stderr, "[lp64-load] payload size mismatch (%zu vs %u)\n",
                expectedSize, payloadSize);
        return 0;
    }

    const auto orders = std::span(payload).subspan(expectedSize);
    if (hdr.viewTeam < 0 || hdr.viewTeam >= 9 || hdr.mapWidth <= 0 || hdr.mapHeight <= 0 ||
        (hdr.version >= 2 && hdr.gameTick > kMaxReplayTicks) || !validateOrders(orders, hdr.gameTick, hdr.version))
        return 0;
    if (validateOnly) return 1;
    if (hdr.mapWidth != g_mapWidth || hdr.mapHeight != g_mapHeight) return 0;

    // A deferred load starts from tick zero. Direct diagnostic loads patch
    // the running scenario without simulating the same ticks a second time.
    const bool replay = hdr.version >= 2 && !g_gameTick;
    restoreOrders(orders, hdr.gameTick, hdr.version, replay);

    // Restore core simulation state
    g_gameTick = hdr.gameTick;
    g_viewTeam = hdr.viewTeam;

    for (int t = 0; t < 9; ++t) {
        g_teamData[t].type = hdr.teams[t].type;
        g_teamData[t].value04 = hdr.teams[t].value04;
        g_teamData[t].funds = hdr.teams[t].funds;
        g_teamData[t].side = hdr.teams[t].side;
        for (int k = 0; k < 9; ++k) {
            g_teamData[t].relationships[k] = hdr.teams[t].relationships[k];
            g_teamData[t].values44[k] = hdr.teams[t].values44[k];
            g_teamData[t].values68[k] = hdr.teams[t].values68[k];
        }
    }
    if (!replay && creditTeams) {
        for (int t = 0; t < 8; ++t) {
            unsigned char *ai = static_cast<unsigned char *>(creditTeams[t]);
            if (ai) {
                *reinterpret_cast<int *>(ai + 236) = 0;
                *reinterpret_cast<int *>(ai + 248) = g_teamData[t].funds;
                *reinterpret_cast<int *>(ai + 636) = 0;
            }
        }
    }

    // Restore matching units by id
    const unsigned char *cursor = payload.data() + sizeof(hdr);
    std::unordered_map<int32_t, SavedUnitState> unitMap;
    unitMap.reserve(hdr.unitCount);
    for (uint32_t i = 0; i < hdr.unitCount; ++i) {
        SavedUnitState su;
        memcpy(&su, cursor, sizeof(su));
        cursor += sizeof(su);
        unitMap[su.id] = su;
    }

    uint32_t unitsRestored = 0;
    EntityIterator it;
    UnitTeamIterator_StartAll(&it);
    SquadMember *u;
    // Vacate all moving units before placing any of them. Otherwise a unit
    // can claim a tile that a later unit in the iterator still occupies.
    while ((u = UnitTeamIterator_Next(&it)) != 0) {
        auto found = unitMap.find(u->id);
        if (found == unitMap.end()) continue;
        const auto &saved = found->second;
        if ((u->flags & 2) && (!(saved.flags & 2) || u->x != saved.x || u->y != saved.y))
            Unit_UnlinkTileOccupant(u);
    }
    UnitTeamIterator_StartAll(&it);
    while ((u = UnitTeamIterator_Next(&it)) != 0) {
        auto found = unitMap.find(u->id);
        if (found != unitMap.end()) {
            const SavedUnitState &su = found->second;
            int posChanged = (u->x != su.x || u->y != su.y);
            int wasOnMap = (u->flags & 2) != 0;
            u->teamIndex = static_cast<unsigned char>(su.teamIndex);
            u->flags = su.flags;
            // Keep the live order and its target together. Older snapshots
            // could store the low half of a pointer in destinationX.
            if (u->order == su.order) u->orderTick = su.orderTick;
            u->tenacity = su.tenacity;
            u->autonomy = su.autonomy;
            u->selfPreservation = su.selfPreservation;
            u->health = su.health;
            u->specialMode = su.specialMode;
            u->x = su.x;
            u->y = su.y;
            if (posChanged) {
                *reinterpret_cast<int *>(u->unknown134 + 0) = su.x * 24;
                *reinterpret_cast<int *>(u->unknown134 + 4) = su.y * 24;
            }
            if ((posChanged || !wasOnMap) && (u->flags & 2))
                Unit_LinkTileOccupant(u);
            u->moveDestinationX = su.moveDestinationX;
            u->moveDestinationY = su.moveDestinationY;
            ++unitsRestored;
        }
    }

    // Restore matching buildings by id
    std::unordered_map<int32_t, SavedBuildingState> buildingMap;
    buildingMap.reserve(hdr.buildingCount);
    for (uint32_t i = 0; i < hdr.buildingCount; ++i) {
        SavedBuildingState sb;
        memcpy(&sb, cursor, sizeof(sb));
        cursor += sizeof(sb);
        buildingMap[sb.id] = sb;
    }

    uint32_t buildingsRestored = 0;
    for (SaveBldg::Building *b = g_buildingList; b != 0; b = b->nextGlobal) {
        auto found = buildingMap.find(b->id);
        if (found != buildingMap.end()) {
            const SavedBuildingState &sb = found->second;
            b->team = sb.team;
            b->state = sb.state;
            b->timerRemaining = sb.timerRemaining;
            b->health = sb.health;
            ++buildingsRestored;
        }
    }

    const int offset = BattleCenterOffset();
    MapView_JumpToPosition(hdr.mapViewX > BattleCenterOffsetX() ? hdr.mapViewX - BattleCenterOffsetX() : 0,
                           hdr.mapViewY > offset ? hdr.mapViewY - offset : 0);
    IgiMinimap_KeepViewportVisible();
    g_saveFlags |= 2u;
    MapView_InvalidateTileRect(0, 0, g_mapWidth - 1, g_mapHeight - 1);
    Igievnt_RebuildUnitGroups();

    fprintf(stderr,
            "[lp64-load] restored tick=%u viewTeam=%d cam=(%d,%d) units=%u/%u buildings=%u/%u crc=0x%08x\n",
            g_gameTick, g_viewTeam, g_mapViewX, g_mapViewY,
            unitsRestored, hdr.unitCount, buildingsRestored, hdr.buildingCount, actualCrc);
    return 1;
}
}

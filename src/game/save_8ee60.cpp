#include "save_orders.h"
#include "battle_interaction.h"
// LP64 override for src/save_8ee60.cpp (provisional_SaveBody_8ee60).
// Writes a portable, CRC-verified LP64 game-state snapshot right after the
// 980-byte retail SaveHeader written by provisional_Save_c_routine_at_0x8f6b0.
// Preserves the real retail SaveHeader + CFile stream + BlockChecksum contract
// while avoiding raw i386 memory-dump pointer swizzling across 154 LP64 structs.

#include "game_report.h"
#include "native_save_format.h"
#include "team_data.h"
#include "unit_full.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>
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
extern unsigned g_gameTick;
extern int g_viewTeam;
extern int g_mapViewX;
extern int g_mapViewY;
extern int g_mapWidth;
extern int g_mapHeight;
extern SaveBldg::Building *g_buildingList;

void __fastcall UnitTeamIterator_StartAll(EntityIterator *it);
SquadMember *__fastcall UnitTeamIterator_Next(EntityIterator *it);

void __fastcall WriteWord(void *out, unsigned value);
size_t __fastcall WriteSizedData(void *out, const void *data, int size);
uint32_t __fastcall BlockChecksum(const void *data, unsigned size);

int __fastcall provisional_SaveBody_8ee60(void *out, WriteResult *result) {
    if (!out || g_gameTick > kMaxReplayTicks) {
        return 0;
    }

    SavedCoreHeader hdr;
    memset(&hdr, 0, sizeof(hdr));
    hdr.magic = kLp64SaveMagic;
    hdr.version = orderVersion();
    hdr.gameTick = g_gameTick;
    hdr.viewTeam = g_viewTeam;
    // Store the same focal point in classic coordinates. No zoom-dependent
    // fields enter the portable save format.
    hdr.mapViewX = g_mapViewX + BattleCenterOffsetX();
    hdr.mapViewY = g_mapViewY + BattleCenterOffset();
    hdr.mapWidth = g_mapWidth;
    hdr.mapHeight = g_mapHeight;

    for (int t = 0; t < 9; ++t) {
        hdr.teams[t].type = g_teamData[t].type;
        hdr.teams[t].value04 = g_teamData[t].value04;
        hdr.teams[t].funds = g_teamData[t].funds;
        hdr.teams[t].side = g_teamData[t].side;
        for (int k = 0; k < 9; ++k) {
            hdr.teams[t].relationships[k] = g_teamData[t].relationships[k];
            hdr.teams[t].values44[k] = g_teamData[t].values44[k];
            hdr.teams[t].values68[k] = g_teamData[t].values68[k];
        }
    }

    std::vector<SavedUnitState> units;
    EntityIterator it;
    UnitTeamIterator_StartAll(&it);
    SquadMember *u;
    while ((u = UnitTeamIterator_Next(&it)) != 0) {
        SavedUnitState su;
        su.id = u->id;
        su.teamIndex = u->teamIndex;
        su.flags = u->flags;
        su.order = u->order;
        su.orderTick = u->orderTick;
        // The order target union can hold a live object pointer. The journal
        // rebuilds it. Keep the two legacy slots zero for stable record sizes.
        su.destinationX = 0;
        su.destinationY = 0;
        su.tenacity = u->tenacity;
        su.autonomy = u->autonomy;
        su.selfPreservation = u->selfPreservation;
        su.health = u->health;
        su.specialMode = u->specialMode;
        su.x = u->x;
        su.y = u->y;
        su.moveDestinationX = u->moveDestinationX;
        su.moveDestinationY = u->moveDestinationY;
        units.push_back(su);
    }

    std::vector<SavedBuildingState> buildings;
    for (SaveBldg::Building *b = g_buildingList; b != 0; b = b->nextGlobal) {
        SavedBuildingState sb;
        sb.id = b->id;
        sb.team = b->team;
        sb.state = b->state;
        sb.timerRemaining = b->timerRemaining;
        sb.health = b->health;
        buildings.push_back(sb);
    }

    hdr.unitCount = static_cast<uint32_t>(units.size());
    hdr.buildingCount = static_cast<uint32_t>(buildings.size());

    std::vector<unsigned char> payload;
    payload.resize(sizeof(hdr) +
                   units.size() * sizeof(SavedUnitState) +
                   buildings.size() * sizeof(SavedBuildingState));
    unsigned char *dst = payload.data();
    memcpy(dst, &hdr, sizeof(hdr));
    dst += sizeof(hdr);
    if (!units.empty()) {
        memcpy(dst, units.data(), units.size() * sizeof(SavedUnitState));
        dst += units.size() * sizeof(SavedUnitState);
    }
    if (!buildings.empty()) {
        memcpy(dst, buildings.data(), buildings.size() * sizeof(SavedBuildingState));
    }

    appendOrders(payload);
    if (payload.size() > 16u * 1024u * 1024u) return 0;
    uint32_t payloadSize = static_cast<uint32_t>(payload.size());
    uint32_t crc = BlockChecksum(payload.data(), payloadSize);

    WriteWord(out, kLp64SaveMagic);
    WriteWord(out, payloadSize);
    WriteWord(out, crc);
    if (WriteSizedData(out, payload.data(), payloadSize) != payloadSize) return 0;

    *result = {hdr, payloadSize, crc};
    return 1;
}
}

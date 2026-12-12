// LP64 override for src/save_8ee60.cpp (provisional_SaveBody_8ee60).
// Writes a portable, CRC-verified LP64 game-state snapshot right after the
// 980-byte retail SaveHeader written by provisional_Save_c_routine_at_0x8f6b0.
// Preserves the real retail SaveHeader + CFile stream + BlockChecksum contract
// while avoiding raw i386 memory-dump pointer swizzling across 154 LP64 structs.

#include "game_report.h"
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

static const uint32_t kLp64SaveMagic = 0x44523634u; // "DR64"
static const uint32_t kLp64SaveVersion = 1u;

struct SavedTeamState {
    int32_t type;
    int32_t value04;
    int32_t funds;
    int32_t side;
    int32_t relationships[9];
    int32_t values44[9];
    int32_t values68[9];
};

struct SavedUnitState {
    int32_t id;
    int32_t teamIndex;
    uint32_t flags;
    int32_t order;
    uint32_t orderTick;
    int32_t destinationX;
    int32_t destinationY;
    int32_t tenacity;
    int32_t autonomy;
    int32_t selfPreservation;
    int32_t health;
    int32_t specialMode;
    int32_t x;
    int32_t y;
    int32_t moveDestinationX;
    int32_t moveDestinationY;
};

struct SavedBuildingState {
    int32_t id;
    int32_t team;
    int32_t state;
    int32_t timerRemaining;
    int32_t health;
};

struct SavedCoreHeader {
    uint32_t magic;
    uint32_t version;
    uint32_t gameTick;
    int32_t viewTeam;
    int32_t mapViewX;
    int32_t mapViewY;
    int32_t mapWidth;
    int32_t mapHeight;
    uint32_t unitCount;
    uint32_t buildingCount;
    SavedTeamState teams[9];
};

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
void __fastcall WriteSizedData(void *out, const void *data, unsigned size);
uint32_t __fastcall BlockChecksum(const void *data, unsigned size);

int __fastcall provisional_SaveBody_8ee60(void *out) {
    if (!out) {
        return 0;
    }

    SavedCoreHeader hdr;
    memset(&hdr, 0, sizeof(hdr));
    hdr.magic = kLp64SaveMagic;
    hdr.version = kLp64SaveVersion;
    hdr.gameTick = g_gameTick;
    hdr.viewTeam = g_viewTeam;
    hdr.mapViewX = g_mapViewX;
    hdr.mapViewY = g_mapViewY;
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
        su.destinationX = u->destinationX;
        su.destinationY = u->destinationY;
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

    uint32_t payloadSize = static_cast<uint32_t>(payload.size());
    uint32_t crc = BlockChecksum(payload.data(), payloadSize);

    WriteWord(out, kLp64SaveMagic);
    WriteWord(out, payloadSize);
    WriteWord(out, crc);
    WriteSizedData(out, payload.data(), payloadSize);

    fprintf(stderr,
            "[lp64-save] saved tick=%u viewTeam=%d cam=(%d,%d) units=%u buildings=%u bytes=%u crc=0x%08x\n",
            hdr.gameTick, hdr.viewTeam, hdr.mapViewX, hdr.mapViewY,
            hdr.unitCount, hdr.buildingCount, payloadSize, crc);
    return 1;
}
}

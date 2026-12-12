#include "dr_types.h"
// Independent reconstruction of GOG 2.1.0.46 decoded DKREIGN.EXE
// RVA [0xc9f00, 0xc9fcf) (207 bytes).
// Existing binding in config/bindings.json: @Build_CancelBuildingOrders@4
// (original Build.c routine name remains unknown; the binding symbol is reused
// per repository policy rather than creating a duplicate-RVA alias).
//
// Compiler profile: vc42-squad.
//
// Semantics:
// Iterates over all 9 per-team infiltrator slots (`building->infiltrators[team]`,
// offset +0x98, stride 8, UnitId::id at +0x9c). For each team index 0..8:
//   1. Looks up the off-map unit via Unit_FindOffMapByIdAndTeam(id, team).
//   2. If found, attempts to eject it via UnitAct_ExitInfiltratedBuilding(unit).
//   3. If ejected (non-zero return):
//      - Calls UnitAct_OrderUnmorph(unit).
//      - Alerts the building owner's AI via AiTeam_NotifyUnderAttack(building->team, unit).
//      - If the spy belongs to the local viewer team (unit->team == g_viewTeam),
//        plays g_msgSfxKlaxon and formats g_msgUactSpyComp at
//        (building->tileX, building->tileY) with (building->team, building->type->description).
//      - Else if the building belongs to the local viewer team (building->team == g_viewTeam),
//        plays g_msgSfxKlaxon and formats g_msgUactSpyInfil at
//        (building->tileX, building->tileY) with (building->type->description).
//      - Sets unit->spyExposedTimer (+0x128) = unit->type->spyExposedDuration (+0xe50).

#include <stddef.h>

#include "unit_id_handle.h"

namespace {

struct InfiltratedBuildingType {
    unsigned char unknown00[0xc8];
    char description[120];         // +0xc8
};

struct InfiltratedBuilding {
    InfiltratedBuildingType *type; // +0x00
    unsigned char unknown04[0x4c]; // +0x04..+0x4f
    int team;                      // +0x50
    unsigned char unknown54[0x1c]; // +0x54..+0x6f
    int tileX;                     // +0x70
    int tileY;                     // +0x74
    unsigned char unknown78[0x20]; // +0x78..+0x97
    UnitId infiltrators[9];        // +0x98..+0xdf
};

struct SpyUnitType {
    unsigned char unknown00[0xe50];
    int spyExposedDuration;        // +0xe50
};

struct SpyUnit {
    SpyUnitType *type;             // +0x00
    unsigned char unknown04[0x0c]; // +0x04..+0x0f
    unsigned char team;            // +0x10
    unsigned char unknown11[0x117]; // +0x11..+0x127
    int spyExposedTimer;           // +0x128
};

DR_I386_SIZE_CHECK(DrBuildingTypeDescOffsetCheck, offsetof(InfiltratedBuildingType, description) == 0xc8);
DR_I386_SIZE_CHECK(DrBuildingTeamOffsetCheck, offsetof(InfiltratedBuilding, team) == 0x50);
DR_I386_SIZE_CHECK(DrBuildingTileXOffsetCheck, offsetof(InfiltratedBuilding, tileX) == 0x70);
DR_I386_SIZE_CHECK(DrBuildingTileYOffsetCheck, offsetof(InfiltratedBuilding, tileY) == 0x74);
DR_I386_SIZE_CHECK(DrBuildingInfiltratorsOffsetCheck, offsetof(InfiltratedBuilding, infiltrators) == 0x98);
DR_I386_SIZE_CHECK(DrSpyUnitTypeDurationOffsetCheck, offsetof(SpyUnitType, spyExposedDuration) == 0xe50);
DR_I386_SIZE_CHECK(DrSpyUnitTeamOffsetCheck, offsetof(SpyUnit, team) == 0x10);
DR_I386_SIZE_CHECK(DrSpyUnitTimerOffsetCheck, offsetof(SpyUnit, spyExposedTimer) == 0x128);

} // namespace

extern "C" {

extern int g_viewTeam;             // RVA 0x34d664
extern void *g_msgSfxKlaxon;       // RVA 0x3183dc
extern void *g_msgUactSpyInfil;    // RVA 0x3183e0
extern void *g_msgUactSpyComp;     // RVA 0x3183e4

SpyUnit *__fastcall Unit_FindOffMapByIdAndTeam(int unitId, int team); // RVA 0x6cbf0
int __fastcall UnitAct_ExitInfiltratedBuilding(SpyUnit *unit);        // RVA 0xa1870
void __fastcall UnitAct_OrderUnmorph(SpyUnit *unit);                  // RVA 0xa1390
void __fastcall AiTeam_NotifyUnderAttack(int teamIndex, SpyUnit *attacker); // RVA 0x791b0
int __fastcall Gamemsg_Play(void *msg);                               // RVA 0x63940
int __cdecl Effect_PlayFormattedAt(void *msg, int x, int y, ...);     // RVA 0x639e0

void __fastcall Build_CancelBuildingOrders(InfiltratedBuilding *building)
{
    int team;
    for (team = 0; team < 9; ++team) {
        SpyUnit *unit = Unit_FindOffMapByIdAndTeam(building->infiltrators[team].id, team);
        if (unit && UnitAct_ExitInfiltratedBuilding(unit)) {
            UnitAct_OrderUnmorph(unit);
            AiTeam_NotifyUnderAttack(building->team, unit);
            if (unit->team == g_viewTeam) {
                Gamemsg_Play(g_msgSfxKlaxon);
                Effect_PlayFormattedAt(
                    g_msgUactSpyComp,
                    building->tileX,
                    building->tileY,
                    building->team,
                    building->type->description);
            } else if (building->team == g_viewTeam) {
                Gamemsg_Play(g_msgSfxKlaxon);
                Effect_PlayFormattedAt(
                    g_msgUactSpyInfil,
                    building->tileX,
                    building->tileY,
                    building->type->description);
            }
            unit->spyExposedTimer = unit->type->spyExposedDuration;
        }
    }
}

} // extern "C"

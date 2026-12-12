#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xc6680, 0xc6ac2) (1090 bytes).
// Source unit: Build.c (called from building tick at 0x4c7f59 when
// (b->type->flags & 0xb8) != 0).
// Queue provenance: provisional_sub_c6680.
// Semantic symbol: Build_UpdateTileUnitInteractions (@Build_UpdateTileUnitInteractions@4).
//
// Services friendly units standing on the building's associated service tile
// (b->tileX + bt->assocOffsetX, b->tileY + bt->assocOffsetY):
// - Ground layer (moveLevel 1): heals biological units (bt->flags & 0x80,
//   unit->type->flags & 0x400), repairs mechanical units (bt->flags & 0x08),
//   and rearms ground units (bt->flags & 0x10).
// - Air layer (moveLevel 0): rearms flying units (bt->flags & 0x20),
//   heals biological units (bt->flags & 0x80), and repairs mechanical units
//   (bt->flags & 0x08).

#include <stddef.h>

#include "building_full.h"
#include "unit_type.h"

struct TileServiceUnit {
    UnitType *type;                           // +0x00
    unsigned char unknown04[0x10 - 0x04];     // +0x04..+0x0f

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;                  // +0x10
    unsigned char unknown11[0xe0 - 0x11];     // +0x11..+0xdf



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_1[32];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_3[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_224_6[8];
#endif
    int health;                               // +0xe0
    unsigned char unknownE4[0x10c - 0xe4];    // +0xe4..+0x10b


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_2[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_5[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_7[4];
#endif
    int infectionState;                       // +0x10c
    int infectionTimer;                       // +0x110
    int infectionDamage;                      // +0x114
};

DR_I386_SIZE_CHECK(DrTileServiceUnitTeamCheck, offsetof(TileServiceUnit, teamIndex) == 0x10);
DR_I386_SIZE_CHECK(DrTileServiceUnitHealthCheck, offsetof(TileServiceUnit, health) == 0xe0);
DR_I386_SIZE_CHECK(DrTileServiceUnitInfectionCheck, offsetof(TileServiceUnit, infectionState) == 0x10c);

enum {
    BUILD_FLAG_REPAIR = 0x08,
    BUILD_FLAG_REARM_GROUND = 0x10,
    BUILD_FLAG_REARM_AIR = 0x20,
    BUILD_FLAG_HEAL = 0x80,

    UNIT_FLAG_BIOLOGICAL = 0x400,
    UNIT_FLAG_NO_REARM = 0x400000,

    TEAM_REL_ALLY = 4,

    BUILD_STATE_ROW_HEAL_REPAIR = 10,
    BUILD_STATE_ROW_REARM = 12,

    BUILD_ANIM_HEAL_REPAIR = 4,
    BUILD_ANIM_REARM = 5,
    BUILD_ANIM_MODE_PULSE = 2
};

extern "C" {

// Retail .data globals parsed by Tfgen (src/tfgen_parse_settings.cpp):
//   0x317924: SetRearmSpeed (legacy binding _proposed_data_317924)
//   0x317928: SetHealSpeed  (legacy binding _proposed_data_317928)
//   0x317934: SetRepairCost (legacy binding _proposed_data_317934)
//   0x317938: SetHealCost   (legacy binding _proposed_data_317938)
extern int g_rearmSpeed;
extern int g_healSpeed;
extern int g_repairCost;
extern int g_healCost;

// Retail .data 20x14 building-state capability table at RVA 0x317940
// (bound as _g_buildingStateCanInteract):
//   row 10 (+0x8c, RVA 0x3179cc): gates heal/repair service
//   row 12 (+0xa8, RVA 0x3179e8): gates rearm service
extern unsigned char g_buildingStateCanInteract[20][14];

TileServiceUnit *__fastcall Unit_AtTile(int moveLevel, int tileX, int tileY);
unsigned char __fastcall Team_HasMutualRelationship(int teamA, int teamB, int relationship);
int __fastcall Ai_GetRepairCredits(int team);
void __fastcall provisional_Team_c_routine_at_0x1ca0(int team, int delta);
void __fastcall Ai_SpendRepairCredits(int team, int credits);
int __fastcall buildingRate(Building *b);
void __fastcall notifyOwner(TileServiceUnit *unit, int newHealth);
void __fastcall Unitmisc_RestorePartsCounters(TileServiceUnit *unit, int percent);

static inline int scaleByBuildingRate(Building *b, int baseAmount) {
    return (buildingRate(b) * baseAmount) / 100;
}

void __fastcall Build_UpdateTileUnitInteractions(Building *b) {
    BuildingType *bt = b->type;
    TileServiceUnit *unit = Unit_AtTile(
        1, b->tileX + bt->assocOffsetX, b->tileY + bt->assocOffsetY);

    if (unit && Team_HasMutualRelationship(b->team, unit->teamIndex, TEAM_REL_ALLY)) {
        if (bt->flags & BUILD_FLAG_HEAL) {
            if (!(unit->type->flags & UNIT_FLAG_BIOLOGICAL))
                return;
            if (unit->health == unit->type->maxHealth && unit->infectionState == 0)
                return;
            if (Ai_GetRepairCredits(b->team) < g_healCost)
                return;
            if (!g_buildingStateCanInteract[BUILD_STATE_ROW_HEAL_REPAIR][b->state])
                return;

            provisional_Team_c_routine_at_0x1ca0(b->team, -g_healCost);
            Ai_SpendRepairCredits(b->team, g_healCost);
            unit->infectionState = 0;
            unit->infectionTimer = 0;
            unit->infectionDamage = 0;
            notifyOwner(unit, unit->health + scaleByBuildingRate(b, g_healSpeed));
            Build_UpdateAnimation(b, BUILD_ANIM_HEAL_REPAIR, BUILD_ANIM_MODE_PULSE);
            return;
        } else if (bt->flags & BUILD_FLAG_REPAIR) {
            if (unit->type->flags & UNIT_FLAG_BIOLOGICAL)
                return;
            if (unit->health == unit->type->maxHealth)
                return;
            if (Ai_GetRepairCredits(b->team) < g_repairCost)
                return;
            if (!g_buildingStateCanInteract[BUILD_STATE_ROW_HEAL_REPAIR][b->state])
                return;

            provisional_Team_c_routine_at_0x1ca0(b->team, -g_repairCost);
            Ai_SpendRepairCredits(b->team, g_repairCost);
            notifyOwner(unit, unit->health + scaleByBuildingRate(b, g_healSpeed));
            Build_UpdateAnimation(b, BUILD_ANIM_HEAL_REPAIR, BUILD_ANIM_MODE_PULSE);
        }

        if (!(unit->type->flags & UNIT_FLAG_NO_REARM) &&
            (bt->flags & BUILD_FLAG_REARM_GROUND) &&
            g_buildingStateCanInteract[BUILD_STATE_ROW_REARM][b->state]) {
            Unitmisc_RestorePartsCounters(unit, scaleByBuildingRate(b, g_rearmSpeed));
            Build_UpdateAnimation(b, BUILD_ANIM_REARM, BUILD_ANIM_MODE_PULSE);
            return;
        }
    }

    unit = Unit_AtTile(
        0, b->tileX + bt->assocOffsetX, b->tileY + bt->assocOffsetY);

    if (unit && Team_HasMutualRelationship(b->team, unit->teamIndex, TEAM_REL_ALLY)) {
        if (!(unit->type->flags & UNIT_FLAG_NO_REARM) &&
            (bt->flags & BUILD_FLAG_REARM_AIR) &&
            g_buildingStateCanInteract[BUILD_STATE_ROW_REARM][b->state]) {
            Unitmisc_RestorePartsCounters(unit, scaleByBuildingRate(b, g_rearmSpeed));
            Build_UpdateAnimation(b, BUILD_ANIM_REARM, BUILD_ANIM_MODE_PULSE);
        }

        if (bt->flags & BUILD_FLAG_HEAL) {
            if (!(unit->type->flags & UNIT_FLAG_BIOLOGICAL))
                return;
            if (unit->health == unit->type->maxHealth && unit->infectionState == 0)
                return;
            if (Ai_GetRepairCredits(b->team) < g_healCost)
                return;
            if (!g_buildingStateCanInteract[BUILD_STATE_ROW_HEAL_REPAIR][b->state])
                return;

            provisional_Team_c_routine_at_0x1ca0(b->team, -g_healCost);
            Ai_SpendRepairCredits(b->team, g_healCost);
            unit->infectionState = 0;
            unit->infectionTimer = 0;
            unit->infectionDamage = 0;
            notifyOwner(unit, unit->health + scaleByBuildingRate(b, g_healSpeed));
            Build_UpdateAnimation(b, BUILD_ANIM_HEAL_REPAIR, BUILD_ANIM_MODE_PULSE);
            return;
        } else if (bt->flags & BUILD_FLAG_REPAIR) {
            if (unit->type->flags & UNIT_FLAG_BIOLOGICAL)
                return;
            if (unit->health == unit->type->maxHealth)
                return;
            if (Ai_GetRepairCredits(b->team) < g_repairCost)
                return;
            if (!g_buildingStateCanInteract[BUILD_STATE_ROW_HEAL_REPAIR][b->state])
                return;

            provisional_Team_c_routine_at_0x1ca0(b->team, -g_repairCost);
            Ai_SpendRepairCredits(b->team, g_repairCost);
            notifyOwner(unit, unit->health + scaleByBuildingRate(b, g_healSpeed));
            Build_UpdateAnimation(b, BUILD_ANIM_HEAL_REPAIR, BUILD_ANIM_MODE_PULSE);
        }
    }
}

}  // extern "C"

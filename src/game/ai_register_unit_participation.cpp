#include "dr_types.h"
// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x89050, 0x89410) (960 bytes), source unit Ai.c.
// Queue symbol provenance: @provisional_sub_89050@4 (@f_89050@4).
// Already bound in config/bindings.json as @Ai_RegisterUnitParticipation@4;
// retail Game_Report format strings refer to it as AI_UnitAdd (Ai.c lines 765..832).
// Local struct views (AiTeamView, AiUnitTypeView, AiUnitView, OverlayView,
// UnitTeamIteratorView) are provisional beyond the offsets observed here.

#include <stddef.h>
#include "game_report.h"
#include "overlay_type.h"
#include "retail_strings.h"
#include "team_data.h"

struct AiTeamView;

struct AiUnitTypeView {
#ifdef DR_PORT_LP64
    unsigned char unknown00[447];
    unsigned char nonScoutFlag;                     // i386 +0x1af, LP64 447
    unsigned char unknown1b0[3256 - 448];
    int waterCapacity;                              // i386 +0xca8, LP64 3256
    unsigned char unknowncac[3268 - 3260];
    int mineralCapacity;                            // i386 +0xcb4, LP64 3268
    unsigned char unknowncb8[3316 - 3272];
    unsigned int flags;                             // i386 +0xce4, LP64 3316
#else
    unsigned char unknown00[0x1af];
    unsigned char nonScoutFlag;                     // +0x1af
    unsigned char unknown1b0[0xca8 - 0x1b0];
    int waterCapacity;                              // +0xca8
    unsigned char unknowncac[0xcb4 - 0xcac];
    int mineralCapacity;                            // +0xcb4
    unsigned char unknowncb8[0xce4 - 0xcb8];
    unsigned int flags;                             // +0xce4
#endif
};

struct AiUnitView {
    AiUnitTypeView *type;                           // +0x00
    int id;                                         // +0x04
    int category;                                   // +0x08
    int moveLevel;                                  // +0x0c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;                        // +0x10
    unsigned char unknown11[0xc8 - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_1[32];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_3[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_6[8];
#endif
    int baseTenacity;                               // +0xc8
    int baseAutonomy;                               // +0xcc
    int baseSelfPreservation;                       // +0xd0
    int tenacity;                                   // +0xd4
    int autonomy;                                   // +0xd8
    int selfPreservation;                           // +0xdc
    unsigned char unknowne0[0x1ec - 0xe0];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_492_2[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_492_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_492_7[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_492_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_492_9[8];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix_492[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_492_10[8];
#endif
    void *squad;                                    // +0x1ec
    unsigned char unknown1f0[0x1f8 - 0x1f0];
    int assignedBuildPrereq;                        // +0x1f8
};

struct OverlayView {
#ifdef DR_PORT_LP64
    unsigned char unknown00[120];
    int typeIndex;                                  // i386 +0x4c, LP64 120
    unsigned char unknown50[176 - 124];
    OverlayView *next;                              // i386 +0x84, LP64 176
#else
    unsigned char unknown00[0x4c];
    int typeIndex;                                  // +0x4c
    unsigned char unknown50[0x84 - 0x50];
    OverlayView *next;                              // +0x84
#endif
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiUnitTypeView, nonScoutFlag) == 447, "LP64 nonScoutFlag");
static_assert(offsetof(AiUnitTypeView, waterCapacity) == 3256, "LP64 waterCapacity");
static_assert(offsetof(AiUnitTypeView, mineralCapacity) == 3268, "LP64 mineralCapacity");
static_assert(offsetof(AiUnitTypeView, flags) == 3316, "LP64 flags");
static_assert(offsetof(AiUnitView, id) == 8, "LP64 id");
static_assert(offsetof(AiUnitView, teamIndex) == 24, "LP64 teamIndex");
static_assert(offsetof(AiUnitView, baseTenacity) == 272, "LP64 baseTenacity");
static_assert(offsetof(AiUnitView, tenacity) == 284, "LP64 tenacity");
static_assert(offsetof(AiUnitView, squad) == 640, "LP64 squad");
static_assert(offsetof(AiUnitView, assignedBuildPrereq) == 656, "LP64 assignedBuildPrereq");
static_assert(offsetof(OverlayView, typeIndex) == 120, "LP64 OverlayView::typeIndex");
static_assert(offsetof(OverlayView, next) == 176, "LP64 OverlayView::next");
#endif

struct UnitTeamIteratorView {
    int opaque[16];
};

DR_I386_SIZE_CHECK(DrOverlayTypeSizeCheck, sizeof(OverlayType) == 0x180);
DR_I386_SIZE_CHECK(DrOverlayTypeFlagsOffsetCheck, offsetof(OverlayType, flags) == 0x17c);
DR_I386_SIZE_CHECK(DrAiUnitTypeFlagsOffsetCheck, offsetof(AiUnitTypeView, flags) == 0xce4);
DR_I386_SIZE_CHECK(DrAiUnitAssignedPrereqOffsetCheck, offsetof(AiUnitView, assignedBuildPrereq) == 0x1f8);

extern "C" {
// Bound .data globals.
extern int g_aiInitialized;                         // RVA 0x1eb7e4
extern AiTeamView **creditTeams;       // RVA 0x1eb7e8
extern OverlayView *statsEntryHead;                 // RVA 0x1e8158
extern OverlayType g_overlayTypes[];                // RVA 0x319260

// Externally bound retail .data string copies (Ai.c paths and Game_Report formats).
extern const char g_aiUnitAddLogFile[];             // RVA 0x1ebec4
extern const char g_aiUnitAddLogFmt[];              // RVA 0x1ebee4
extern const char g_aiUnitAddCcLogFile[];           // RVA 0x1ebf00
extern const char g_aiUnitAddCcLogFmt[];            // RVA 0x1ebf20
extern const char g_aiUnitAddTransportLogFile[];    // RVA 0x1ebf48
extern const char g_aiUnitAddTransportLogFmt[];     // RVA 0x1ebf68
extern const char g_aiUnitAddBuildingAssocLogFile[]; // RVA 0x1ebfa4
extern const char g_aiUnitAddBuildingAssocLogFmt[]; // RVA 0x1ebfc4
extern const char g_aiUnitAddScoutingLogFile[];     // RVA 0x1ebffc
extern const char g_aiUnitAddScoutingLogFmt[];      // RVA 0x1ec01c
extern const char g_aiUnitAddCombatLogFile[];       // RVA 0x1ec048
extern const char g_aiUnitAddCombatLogFmt[];        // RVA 0x1ec068

// Claimed callees.
int __fastcall Team_GetRelationship(int first, int second);
void __fastcall Unit_ApplyDisguise(AiUnitView *unit, AiUnitTypeView *type, int team);
void __fastcall provisional_sub_41c60(AiUnitView *unit, OverlayType *overlayType);
void __fastcall provisional_Aibuild_c_routine_at_0x4a7c0(AiTeamView *team, AiUnitView *unit);
void __fastcall provisional_Aibuild_c_routine_at_0x4a980(AiTeamView *team, AiUnitView *unit);
void __fastcall UnitTeamIterator_Start(UnitTeamIteratorView *it, int team, int relMask, int moveType);
AiUnitView *__fastcall UnitTeamIterator_Next(UnitTeamIteratorView *it);
void __fastcall provisional_Unitact_c_routine_at_0xa1ff0(AiUnitView *unit, int mode);

// Unbound callees:
// RVA 0x583c0: Ai_parts.c helper adding unit to team->unassignedUnits (immediately before AiParts_SubtractUnit at 0x583e0).
void __fastcall AiParts_AddUnit(AiUnitView *unit);
// RVA 0xa2920: Unitact.c helper scanning unitType parts/weapons for a weapon matching target (or first weapon if target == 0).
void *__fastcall UnitType_FindWeapon(AiUnitTypeView *unitType, void *target);
}

static inline void applyInitialMorphAndDisguise(AiUnitView *unit)
{
    if (unit->type->flags & 0x2) {
        OverlayType *chosen = 0;
        OverlayView *overlay = statsEntryHead;
        while (!chosen && overlay) {
            if (g_overlayTypes[overlay->typeIndex].flags & 0x1) {
                chosen = &g_overlayTypes[overlay->typeIndex];
                provisional_sub_41c60(unit, chosen);
            } else {
                overlay = overlay->next;
            }
        }
    }

    if (unit->type->flags & 0x4) {
        AiUnitTypeView *disguiseType = 0;
        int team = 0;
        while (!disguiseType && team < 8) {
            if (Team_GetRelationship(unit->teamIndex, team) == 1) {
                UnitTeamIteratorView it;
                UnitTeamIterator_Start(&it, team, 0, 6);
                while (!disguiseType) {
                    AiUnitView *other = UnitTeamIterator_Next(&it);
                    if (!other) {
                        break;
                    }
                    if (other->type->flags & 0x8) {
                        disguiseType = other->type;
                        Unit_ApplyDisguise(unit, disguiseType, team);
                    }
                }
            }
            team++;
        }
    }
}

extern "C" void __fastcall Ai_RegisterUnitParticipation(AiUnitView *unit)
{
    if (!g_aiInitialized) {
        return;
    }

    if (g_teamData[unit->teamIndex].type != 2) {
        return;
    }

    g_reportFile = DR_STR(g_aiUnitAddLogFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 765;
    Game_Report(0x100, DR_STR(g_aiUnitAddLogFmt, "AI_UnitAdd Team %d ptr %d\n"), unit->teamIndex, unit->id);

    unit->squad = 0;
    unit->assignedBuildPrereq = 0;

    void *weapon = UnitType_FindWeapon(unit->type, 0);
    if (weapon) {
        unit->baseAutonomy = 2;
        unit->autonomy = 2;
    } else {
        unit->baseAutonomy = 1;
        unit->autonomy = 1;
    }
    unit->baseTenacity = 1;
    unit->tenacity = 1;
    unit->baseSelfPreservation = 1;
    unit->selfPreservation = 1;

    if (unit->type->flags & 0x100) {
        g_reportFile = DR_STR(g_aiUnitAddCcLogFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 792;
        Game_Report(0x100, DR_STR(g_aiUnitAddCcLogFmt, "AI_UnitAdd (CC)       Team %d Unit %d"), unit->teamIndex, unit->id);
        provisional_Aibuild_c_routine_at_0x4a7c0(creditTeams[unit->teamIndex], unit);
    } else if (unit->type->waterCapacity || unit->type->mineralCapacity) {
        g_reportFile = DR_STR(g_aiUnitAddTransportLogFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 801;
        Game_Report(0x100, DR_STR(g_aiUnitAddTransportLogFmt, "AI_UnitAdd (Water or Mineral transport)  Team %d Unit %d"), unit->teamIndex, unit->id);
        provisional_Aibuild_c_routine_at_0x4a980(creditTeams[unit->teamIndex], unit);
    } else if (unit->category == 2) {
        g_reportFile = DR_STR(g_aiUnitAddBuildingAssocLogFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 808;
        Game_Report(0x100, DR_STR(g_aiUnitAddBuildingAssocLogFmt, "AI_UnitAdd (Building Associated Unit)  Team %d Unit %d"), unit->teamIndex, unit->id);
    } else if (!weapon && !(unit->type->flags & 0x10081) && !unit->type->nonScoutFlag) {
        g_reportFile = DR_STR(g_aiUnitAddScoutingLogFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 821;
        Game_Report(0x100, DR_STR(g_aiUnitAddScoutingLogFmt, "AI_UnitAdd (Scounting)   Team %d Unit %d"), unit->teamIndex, unit->id);
        applyInitialMorphAndDisguise(unit);
        provisional_Unitact_c_routine_at_0xa1ff0(unit, 0);
    } else {
        g_reportFile = DR_STR(g_aiUnitAddCombatLogFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 832;
        Game_Report(0x100, DR_STR(g_aiUnitAddCombatLogFmt, "AI_UnitAdd (Combat)   Team %d Unit %d"), unit->teamIndex, unit->id);
        applyInitialMorphAndDisguise(unit);
        AiParts_AddUnit(unit);
    }
}

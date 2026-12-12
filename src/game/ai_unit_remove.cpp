#include "dr_types.h"
// LP64 override for src/ai_unit_remove.cpp (AI_UnitRemove, RVA 0x89410).
// Fixes UnitType LP64 offsets (waterCapacity=3256, mineralCapacity=3268, flags=3316)
// and SquadMember::isBuilding (int at 672, avoiding 8-byte overlap with buildResult at 676).

#include <stddef.h>
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"

struct AiTeamView;

struct AiContextView {
    AiTeamView *teams[9];
};

struct AiUnitTypeView {
#ifdef DR_PORT_LP64
    unsigned char unknown00[3256];
    int waterCapacity;                              // i386 +0xca8, LP64 3256
    unsigned char unknowncac[3268 - 3260];
    int mineralCapacity;                            // i386 +0xcb4, LP64 3268
    unsigned char unknowncb8[3316 - 3272];
    unsigned int flags;                             // i386 +0xce4, LP64 3316
#else
    unsigned char unknown00[0xca8];
    int waterCapacity;
    unsigned char unknowncac[0xcb4 - 0xcac];
    int mineralCapacity;
    unsigned char unknowncb8[0xce4 - 0xcb8];
    unsigned int flags;
#endif
};

struct AiUnitView {
    AiUnitTypeView *type;                           // +0x00 (LP64: 0)
    int id;                                         // +0x04 (LP64: 8)
    int category;                                   // +0x08 (LP64: 12)
    int moveLevel;                                  // +0x0c (LP64: 16)
#ifdef DR_PORT_LP64
    unsigned char pad20[4];
    unsigned char teamIndex;                        // LP64: 24
    unsigned char pad25[656 - 25];
    int assignedBuildPrereq;                        // LP64: 656
    int buildCost;                                  // LP64: 660
    unsigned char pad664[672 - 664];
    int buildingUnderConstruction;                  // LP64: 672 (int isBuilding; i386 +0x200)
    int buildResult;                                // LP64: 676 (i386 +0x204)
    unsigned char pad680[684 - 680];
    int reservationIndex;                           // LP64: 684 (i386 +0x208)
#else
    unsigned char teamIndex;
    unsigned char unknown11[0x1f8 - 0x11];
    int assignedBuildPrereq;
    unsigned char unknown1fc[0x200 - 0x1fc];
    int buildingUnderConstruction;
    unsigned char unknown204[0x208 - 0x204];
    int reservationIndex;
#endif
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiUnitTypeView, waterCapacity) == 3256, "LP64 waterCapacity");
static_assert(offsetof(AiUnitTypeView, mineralCapacity) == 3268, "LP64 mineralCapacity");
static_assert(offsetof(AiUnitTypeView, flags) == 3316, "LP64 flags");
static_assert(offsetof(AiUnitView, id) == 8, "LP64 id");
static_assert(offsetof(AiUnitView, teamIndex) == 24, "LP64 teamIndex");
static_assert(offsetof(AiUnitView, assignedBuildPrereq) == 656, "LP64 assignedBuildPrereq");
static_assert(offsetof(AiUnitView, buildingUnderConstruction) == 672, "LP64 isBuilding");
static_assert(offsetof(AiUnitView, reservationIndex) == 684, "LP64 reservationIndex");
#endif

extern "C" {
extern int g_aiInitialized;
extern AiContextView *creditTeams;

extern const char retail_source_path_001ec090[];
extern const char g_aiUnitRemoveLogFmt[];
extern const char retail_source_path_001ec0d0[];
extern const char g_aiUnitRemoveCcLogFmt[];
extern const char retail_source_path_001ec11c[];
extern const char g_aiUnitRemoveAssignedCcBuildingMsg[];
extern const char retail_source_path_001ec180[];
extern const char g_aiUnitRemoveAssignedCcDeadMsg[];
extern const char retail_source_path_001ec1d4[];
extern const char g_aiUnitRemoveUnassignedCcMsg[];
extern const char retail_source_path_001ec220[];
extern const char g_aiUnitRemoveTransportLogFmt[];
extern const char retail_source_path_001ec27c[];
extern const char g_aiUnitRemoveBuildingAssocLogFmt[];
extern const char retail_source_path_001ec2d8[];
extern const char g_aiUnitRemoveCombatLogFmt[];

void __fastcall Aibuild_CompletePendingUnit(int team, int prereqType);
void __fastcall provisional_Aibuild_c_routine_at_0x4a810(AiTeamView *team, AiUnitView *unit);
void __fastcall provisional_sub_4a9d0(AiTeamView *team, AiUnitView *unit);
void __fastcall provisional_Aibuild_c_routine_at_0x4ab20(AiTeamView *team, AiUnitView *unit);
void __fastcall AiParts_SubtractUnit(AiUnitView *unit);
void __fastcall AIBuild_ReleaseReservation(int team, int reservationIndex);
void __fastcall AI_RefundPrespentCredits(int team, void *building, AiUnitView *unit);

void __fastcall AI_UnitRemove(AiUnitView *unit)
{
    if (!g_aiInitialized) {
        return;
    }

    if (g_teamData[unit->teamIndex].type != 2) {
        return;
    }

    AiTeamView *aiTeam = creditTeams->teams[unit->teamIndex];

    g_reportFile = DR_STR(retail_source_path_001ec090, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 862;
    Game_Report(0x100, DR_STR(g_aiUnitRemoveLogFmt, "AI_UnitRemove Team %d Unit %d\n"), unit->teamIndex, unit->id);

    if (unit->type->flags & 0x100) {
        g_reportFile = DR_STR(retail_source_path_001ec0d0, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 869;
        Game_Report(0x100, DR_STR(g_aiUnitRemoveCcLogFmt, "AI_UnitRemove (CC)       Team %d Unit %d"), unit->teamIndex, unit->id);

        if (unit->assignedBuildPrereq) {
            if (unit->buildingUnderConstruction) {
                g_reportFile = DR_STR(retail_source_path_001ec11c, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
                g_reportLine = 877;
                Game_Report(0x100, DR_STR(g_aiUnitRemoveAssignedCcBuildingMsg, "  Removing assigned construction crew with bldg under construction\n"));
                AIBuild_ReleaseReservation(unit->teamIndex, unit->reservationIndex);
            } else {
                g_reportFile = DR_STR(retail_source_path_001ec180, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
                g_reportLine = 884;
                Game_Report(0x100, DR_STR(g_aiUnitRemoveAssignedCcDeadMsg, "  Removing assigned construction crew - shot dead\n"));
                Aibuild_CompletePendingUnit(unit->teamIndex, unit->assignedBuildPrereq);
                AIBuild_ReleaseReservation(unit->teamIndex, unit->reservationIndex);
                AI_RefundPrespentCredits(unit->teamIndex, 0, unit);
            }
        } else {
            g_reportFile = DR_STR(retail_source_path_001ec1d4, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
            g_reportLine = 902;
            Game_Report(0x100, DR_STR(g_aiUnitRemoveUnassignedCcMsg, "  Removing unassigned construction crew\n"));
            provisional_Aibuild_c_routine_at_0x4a810(creditTeams->teams[unit->teamIndex], unit);
        }
    } else if (unit->type->waterCapacity || unit->type->mineralCapacity) {
        g_reportFile = DR_STR(retail_source_path_001ec220, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 911;
        Game_Report(0x100, DR_STR(g_aiUnitRemoveTransportLogFmt, "AI_UnitRemove (Water or Mineral transport)  Team %d Unit %d"), unit->teamIndex, unit->id);
        provisional_sub_4a9d0(aiTeam, unit);
        provisional_Aibuild_c_routine_at_0x4ab20(aiTeam, unit);
    } else if (unit->category == 2) {
        g_reportFile = DR_STR(retail_source_path_001ec27c, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 921;
        Game_Report(0x100, DR_STR(g_aiUnitRemoveBuildingAssocLogFmt, "AI_UnitRemove (Building Associated Unit)   Team %d Unit %d"), unit->teamIndex, unit->id);
    } else {
        g_reportFile = DR_STR(retail_source_path_001ec2d8, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 927;
        Game_Report(0x100, DR_STR(g_aiUnitRemoveCombatLogFmt, "AI_UnitRemove (Combat)   Team %d Unit %d"), unit->teamIndex, unit->id);
        AiParts_SubtractUnit(unit);
    }
}
}

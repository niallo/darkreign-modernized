// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x899c0, 0x89a7b) (187 bytes), source unit Ai.c.
// Queue symbol: @Ai_BuildingStalled@4.
// Semantic name AI_BuildingStalled / Ai_BuildingStalled is established by the
// Game_Report format string at RVA 0x1ec5ac ("AI_BuildingStalled Team %d ptr %d\n")
// and the source path at RVA 0x1ec58c ("D:\\Dev\\Projects\\DarkReign\\Ai.c"), line 1153.
// Layouts for AiContextView and AiUnitView are provisional views covering only
// the offsets observed in this function and sibling Ai.c / Aibuild.c routines.

#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"

struct AiTeamView;

struct AiContextView {
    AiTeamView *teams[9];
};

struct AiUnitView {
    unsigned char unknown00[0x10];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[8];
#endif
    unsigned char teamIndex;          // +0x10
    unsigned char unknown11[0x1f8 - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504_1[52];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504_3[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504_5[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504_6[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504_7[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504_10[8];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix2_504[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504_11[8];
#endif
    int assignedBuildPrereq;          // +0x1f8
    int buildCost;                    // +0x1fc


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_512_2[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_512_8[4];
#endif
    int isBuilding;                   // +0x200
    int buildResult;                  // +0x204

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_520_9[4];
#endif
    int reservationIndex;             // +0x208
};

extern "C" {

// Bound .data global at RVA 0x1eb7e8.
extern AiContextView *creditTeams;

// Externally bound retail .data strings (Ai.c path and Game_Report format).
extern const char g_aiBuildingStalledSourcePath[]; // RVA 0x1ec58c: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
extern const char g_aiBuildingStalledFormat[];     // RVA 0x1ec5ac: "AI_BuildingStalled Team %d ptr %d\n"

// Claimed/bound callees.
void __fastcall Aibuild_CompletePendingUnit(int team, int prereqType);              // RVA 0x4a4f0
void __fastcall AIBuild_ReleaseReservation(int team, int reservationIndex);         // RVA 0x4aff0
void __fastcall AI_RefundPrespentCredits(int team, void *building, AiUnitView *unit); // RVA 0x89c40

// Semantic aliases for claimed callees with legacy provisional names:
// RVA 0x4a7c0 (claimed as @provisional_Aibuild_c_routine_at_0x4a7c0@8; format string "AIBuild_UnassignedCCAdd team %d CC %d\n").
void __fastcall provisional_Aibuild_c_routine_at_0x4a7c0(AiTeamView *team, AiUnitView *unit);
// RVA 0xa0e40 (claimed as @provisional_sub_a0e40@4 in src/unit_reset_orders.cpp).
void __fastcall provisional_sub_a0e40(AiUnitView *unit);

void __fastcall Ai_BuildingStalled(AiUnitView *unit)
{
    if (g_teamData[unit->teamIndex].type != 2) {
        return;
    }

    AiTeamView *aiTeam = creditTeams->teams[unit->teamIndex];

    g_reportFile = DR_STR(g_aiBuildingStalledSourcePath, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 1153;
    Game_Report(0x100, DR_STR(g_aiBuildingStalledFormat, "AI_BuildingStalled Team %d ptr %d\n"),
                unit->teamIndex, unit);

    Aibuild_CompletePendingUnit(unit->teamIndex, unit->assignedBuildPrereq);
    AIBuild_ReleaseReservation(unit->teamIndex, unit->reservationIndex);
    AI_RefundPrespentCredits(unit->teamIndex, 0, unit);
    provisional_Aibuild_c_routine_at_0x4a7c0(aiTeam, unit);
    provisional_sub_a0e40(unit);

    unit->assignedBuildPrereq = 0;
    unit->buildCost = 0;
    unit->isBuilding = 0;
    unit->buildResult = 0;
    unit->reservationIndex = 0;
}

} // extern "C"

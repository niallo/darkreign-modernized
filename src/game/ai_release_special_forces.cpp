#include "dr_types.h"
// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x8aa60, 0x8ab13) (179 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (lines 2112, 2113, 2137).
// Queue / provisional symbol provenance: @provisional_sub_8aa60@4.
// Called from Endcond action execution (src/endcond_7f840.cpp, sfclear_list / releaseSpecialForces).
// Local AiSpecialForce view matches src/ai_find_special_forces.cpp (id at +0x00,
// unitIds LinkList at +0x04 with count at +0x0c, teamIndex at +0x18).

#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"
#include "unit.h"
#include "unit_type.h"

struct AiSpecialForce {
    int id;
    LinkList unitIds;
    int teamIndex;
};

extern "C" {
extern int g_aiSpecialForcesActive;  // RVA 0x1eb7ec

// Externally bound retail .data string symbols (verified via DR_ASSERT_FILE_AT / DR_STR).
extern const char g_aiReleaseSpecialForcesInitExpr[];    // RVA 0x1ecd08 ("special_forces_initialised")
extern const char g_aiReleaseSpecialForcesInitFile[];    // RVA 0x1ecd24 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiReleaseSpecialForcesEntryExpr[];   // RVA 0x1ecd44 ("sf")
extern const char g_aiReleaseSpecialForcesEntryFile[];   // RVA 0x1ecd48 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiReleaseSpecialForcesReportFile[];  // RVA 0x1ecd68 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiReleaseSpecialForcesReportFmt[];   // RVA 0x1ecd88 ("Released %s #%d team %d sfid %d")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
SquadMember *__fastcall Unit_FindByIdAndTeam(int unitId, int team);
void __fastcall Ai_RegisterUnitParticipation(SquadMember *unit);
}

extern "C" void __fastcall Ai_ReleaseSpecialForces(AiSpecialForce *sf) {
    int i;
    SquadMember *unit;

    if (!g_aiSpecialForcesActive) {
        DR_ASSERT_FILE_AT(
            2112,
            g_aiReleaseSpecialForcesInitFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiReleaseSpecialForcesInitExpr, "special_forces_initialised");
    }

    if (!sf) {
        DR_ASSERT_FILE_AT(
            2113,
            g_aiReleaseSpecialForcesEntryFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiReleaseSpecialForcesEntryExpr, "sf");
    }

    for (i = 0; i < sf->unitIds.count; ++i) {
        unit = Unit_FindByIdAndTeam(reinterpret_cast<dr_iptr>(List_At(&sf->unitIds, i)), -1);
        if (unit) {
            g_reportFile = DR_STR(
                g_aiReleaseSpecialForcesReportFile,
                "D:\\Dev\\Projects\\DarkReign\\Ai.c");
            g_reportLine = 2137;
            Game_Report(
                0x100,
                DR_STR(
                    g_aiReleaseSpecialForcesReportFmt,
                    "Released %s #%d team %d sfid %d"),
                unit->type->symbol,
                unit->id,
                static_cast<int>(unit->teamIndex),
                sf->id);
            Ai_RegisterUnitParticipation(unit);
        }
    }

    List_Clear(&sf->unitIds);
}

#include "dr_types.h"
// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x8ab20, 0x8abeb) (203 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (lines 2159, 2160, 2186).
// Queue / provisional symbol provenance: @provisional_sub_8ab20@8.
// Local AiSpecialForce view matches src/ai_find_special_forces.cpp and
// src/ai_write_special_forces.cpp (id at +0x00, unitIds LinkList at +0x04 with
// count at +0x0c, teamIndex at +0x18).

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
extern const char g_aiGiveSpecialForcesInitExpr[];    // RVA 0x1ecda8 ("special_forces_initialised")
extern const char g_aiGiveSpecialForcesInitFile[];    // RVA 0x1ecdc4 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiGiveSpecialForcesEntryExpr[];   // RVA 0x1ecde4 ("sf")
extern const char g_aiGiveSpecialForcesEntryFile[];   // RVA 0x1ecde8 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiGiveSpecialForcesReportFile[];  // RVA 0x1ece08 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiGiveSpecialForcesReportFmt[];   // RVA 0x1ece28 ("Given %s #%d team %d->%d sfid %d")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
SquadMember * __fastcall Unit_FindByIdAndTeam(int unitId, int team);
void __fastcall Unit_ChangeTeam(SquadMember *unit, int newTeam, int skipUpdate);
}

extern "C" void __fastcall Ai_GiveSpecialForces(AiSpecialForce *sf, int newTeam) {
    int i;
    SquadMember *unit;

    if (!g_aiSpecialForcesActive) {
        DR_ASSERT_FILE_AT(
            2159,
            g_aiGiveSpecialForcesInitFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiGiveSpecialForcesInitExpr, "special_forces_initialised");
    }

    if (!sf) {
        DR_ASSERT_FILE_AT(
            2160,
            g_aiGiveSpecialForcesEntryFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiGiveSpecialForcesEntryExpr, "sf");
    }

    for (i = 0; i < sf->unitIds.count; ++i) {
        unit = Unit_FindByIdAndTeam(reinterpret_cast<dr_iptr>(List_At(&sf->unitIds, i)), -1);
        if (unit && unit->teamIndex != newTeam) {
            g_reportFile = DR_STR(g_aiGiveSpecialForcesReportFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
            g_reportLine = 2186;
            Game_Report(
                256,
                DR_STR(g_aiGiveSpecialForcesReportFmt, "Given %s #%d team %d->%d sfid %d"),
                unit->type->symbol,
                unit->id,
                unit->teamIndex,
                newTeam,
                sf->id);
            Unit_ChangeTeam(unit, newTeam, 1);
        }
    }
}

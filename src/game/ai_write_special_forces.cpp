#include "dr_types.h"
// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x8abf0, 0x8ace7) (247 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (lines 2213, 2220).
// Queue symbol: @Ai_WriteSpecialForces@4.
// Local AiSpecialForce view matches src/ai_find_special_forces.cpp (id at +0x00,
// unitIds LinkList at +0x04 with count at +0x0c, teamIndex at +0x18).

#include <stdio.h>

#include "linklist.h"
#include "retail_strings.h"

struct AiSpecialForce {
    int id;
    LinkList unitIds;
    int teamIndex;
};

extern "C" {
extern LinkList g_aiSpecialForces;   // RVA 0x318a90 (count at +0x08 -> 0x318a98)

// Externally bound retail .data string symbols (verified via DR_ASSERT_FILE_AT / DR_STR).
extern const char g_aiWriteSpecialForcesFileExpr[];     // RVA 0x1ece4c ("file")
extern const char g_aiWriteSpecialForcesFilePath[];     // RVA 0x1ece54 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiWriteSpecialForcesEntryExpr[];    // RVA 0x1ece74 ("sf")
extern const char g_aiWriteSpecialForcesEntryPath[];    // RVA 0x1ece78 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiWriteSpecialForcesHeaderFmt[];    // RVA 0x1ece98 ("DefineSpecialForces ( %d %d )\n")
extern const char g_aiWriteSpecialForcesOpenBrace[];    // RVA 0x1eceb8 ("{\n")
extern const char g_aiWriteSpecialForcesUnitIdFmt[];    // RVA 0x1ecebc ("  %d")
extern const char g_aiWriteSpecialForcesUnitsNewline[]; // RVA 0x1ecec4 ("\n")
extern const char g_aiWriteSpecialForcesCloseBrace[];   // RVA 0x1ecec8 ("}\n")
extern const char g_aiWriteSpecialForcesEntryNewline[]; // RVA 0x1ececc ("\n")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
}

extern "C" void __fastcall Ai_WriteSpecialForces(FILE *file) {
    AiSpecialForce *sf;
    int i;
    int j;

    if (!file) {
        DR_ASSERT_FILE_AT(
            2213,
            g_aiWriteSpecialForcesFilePath, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiWriteSpecialForcesFileExpr, "file");
    }

    for (i = 0; i < g_aiSpecialForces.count; ++i) {
        sf = static_cast<AiSpecialForce *>(List_At(&g_aiSpecialForces, i));
        if (!sf) {
            DR_ASSERT_FILE_AT(
                2220,
                g_aiWriteSpecialForcesEntryPath, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                g_aiWriteSpecialForcesEntryExpr, "sf");
        }

        fprintf(
            file,
            DR_STR(g_aiWriteSpecialForcesHeaderFmt, "DefineSpecialForces ( %d %d )\n"),
            sf->id,
            sf->teamIndex);
        fprintf(file, DR_STR(g_aiWriteSpecialForcesOpenBrace, "{\n"));

        for (j = 0; j < sf->unitIds.count; ++j) {
            fprintf(
                file,
                DR_STR(g_aiWriteSpecialForcesUnitIdFmt, "  %d"),
                static_cast<int>(reinterpret_cast<dr_iptr>(List_At(&sf->unitIds, j))));
        }

        fprintf(file, DR_STR(g_aiWriteSpecialForcesUnitsNewline, "\n"));
        fprintf(file, DR_STR(g_aiWriteSpecialForcesCloseBrace, "}\n"));
        fprintf(file, DR_STR(g_aiWriteSpecialForcesEntryNewline, "\n"));
    }
}

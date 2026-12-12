// GOG 2.1.0.46 DKREIGN.EXE, decoded image c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// RVA [0x89e40, 0x89f14) (212 B); queue @provisional_sub_89e40@0.
// Ai.c line 1455 diagnostic establishes the operation's original spelling.
#include "linklist.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void *slot);
void Game_Report(int category, const char *format, ...);
extern int g_aiSpecialForcesActive;
extern int g_aiGroupIterationTeam;
extern void *g_aiCurrentSpecialForce;
extern LinkList g_aiSpecialForces;
extern const char *g_reportFile;
extern int g_reportLine;
extern const char retail_source_path_001ec9f8[];
extern const char g_aiSpecialForceDestroyPtrExpr[];
}

// Existing bound Ai.c string storage: earlier copies are addressed by reviewed
// addends to the existing RVA 0x1ec9f8 symbol, avoiding duplicate-RVA aliases.
#define AI_CLOSE_FILE (retail_source_path_001ec9f8 - 220)
#define AI_CLOSE_MESSAGE (retail_source_path_001ec9f8 - 188)
#define AI_ENTRY_FILE (retail_source_path_001ec9f8 - 132)
#define AI_ENTRY_EXPR (retail_source_path_001ec9f8 - 136)

struct AiSpecialForce {
    int id;
    LinkList unitIds;
};

extern "C" void __fastcall AI_SpecialForcesClose()
{
    if (!g_aiSpecialForcesActive) {
        g_reportFile = AI_CLOSE_FILE; // RVA 0x1ec91c: "D:\\Dev\\Projects\\DarkReign\\Ai.c"
        g_reportLine = 1455;
        Game_Report(1, AI_CLOSE_MESSAGE); // RVA 0x1ec93c: "AI_SpecialForcesClose called without matching Open\n"
        return;
    }
    while (g_aiSpecialForces.count) {
        AiSpecialForce *force = (AiSpecialForce *)List_At(&g_aiSpecialForces, 0);
        if (!force) {
            Game_Assert(1463, AI_ENTRY_FILE, AI_ENTRY_EXPR); // 0x1ec974 "D:\\Dev\\Projects\\DarkReign\\Ai.c", 0x1ec970 "sf"
        }
        AiSpecialForce *destroyed = force;
        if (!force) {
            DR_ASSERT_AT(1532, retail_source_path_001ec9f8, g_aiSpecialForceDestroyPtrExpr, "sf");
        }
        List_RemoveFirst(&g_aiSpecialForces, destroyed);
        List_Clear(&destroyed->unitIds);
        Game_FreeSlot(&destroyed);
        g_aiGroupIterationTeam = -1;
        g_aiCurrentSpecialForce = 0;
    }
    g_aiSpecialForcesActive = 0;
}

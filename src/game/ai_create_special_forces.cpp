// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x89f20, 0x89fae) (142 bytes).
// Ai.c (lines 1490, 1494): allocates and initializes an AiSpecialForces group
// for a team, assigning or reserving its part ID and prepending it to
// g_aiSpecialForces.
// Existing binding at 0x89f20: @Ai_CreateSpecialForces@8.
#include "linklist.h"
#include "retail_strings.h"

struct AiSpecialForces {
    int id;
    LinkList units;
    int teamId;
    int areaWidth;
    int areaHeight;
    int areaX;
    int areaY;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned size);
int __fastcall Part_AllocateId();
void __fastcall Part_ReserveId(int id);

extern int g_aiSpecialForcesActive;
extern LinkList g_aiSpecialForces;
extern const char retail_source_path_001ec9b0[];
extern const char retail_source_path_001ec9d4[];
extern const char g_aiSpecialForcesInitAssertCond[];
extern const char g_aiSpecialForcesAllocAssertCond[];

AiSpecialForces *__fastcall Ai_CreateSpecialForces(int teamId, int id) {
    if (!g_aiSpecialForcesActive) {
        DR_ASSERT_FILE_AT(
            1490,
            retail_source_path_001ec9b0, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiSpecialForcesInitAssertCond, "special_forces_initialised");
    }
    AiSpecialForces *sf = (AiSpecialForces *)Game_Allocate(sizeof(AiSpecialForces));
    if (!sf) {
        DR_ASSERT_FILE_AT(
            1494,
            retail_source_path_001ec9d4, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiSpecialForcesAllocAssertCond, "sf");
    }
    if (id == -1) {
        id = Part_AllocateId();
    } else {
        Part_ReserveId(id);
    }
    sf->teamId = teamId;
    sf->id = id;
    sf->areaWidth = -1;
    sf->areaHeight = 0;
    sf->areaX = 0;
    sf->areaY = 0;
    List_Init(&sf->units);
    List_Prepend(&g_aiSpecialForces, sf);
    return sf;
}
}

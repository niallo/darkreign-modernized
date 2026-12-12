/*
 * Recovery unit for GOG 2.1.0.46 DKREIGN.EXE RVA 0x89fb0 (90 bytes).
 * Queue symbol: provisional_sub_89fb0
 * Semantic name: Ai_DestroySpecialForce
 * Source clue: D:\Dev\Projects\DarkReign\Ai.c line 1532
 */

#include "retail_strings.h"

extern "C" {

extern int g_aiGroupIterationTeam;
extern void *g_aiCurrentSpecialForce;
extern char g_aiSpecialForces[];
extern char retail_source_path_001ec9f8[];
extern char g_aiSpecialForceDestroyPtrExpr[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall List_RemoveFirst(void *list, void *item);
void __fastcall List_Clear(void *list);
void __fastcall Game_FreeSlot(void **slot);

struct AiSpecialForce {
    int header;
    int unitsList;
};

void __fastcall Ai_DestroySpecialForce(AiSpecialForce *sf)
{
    AiSpecialForce *localSf = sf;

    if (localSf == 0) {
        DR_ASSERT_FILE_AT(
            1532,
            retail_source_path_001ec9f8,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiSpecialForceDestroyPtrExpr,
            "sf");
    }

    List_RemoveFirst(g_aiSpecialForces, localSf);
    List_Clear(&localSf->unitsList);
    Game_FreeSlot((void **)&localSf);
    g_aiGroupIterationTeam = -1;
    g_aiCurrentSpecialForce = 0;
}

}

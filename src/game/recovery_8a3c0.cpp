/*
 * Recovery unit for GOG 2.1.0.46 DKREIGN.EXE RVA 0x8a3c0 (99 bytes).
 * Queue symbol: provisional_sub_8a3c0
 * Semantic name: Ai_AddUnitToSpecialForce
 * Source clue: D:\Dev\Projects\DarkReign\Ai.c lines 1723, 1724, 1759
 */

#include "retail_strings.h"

extern "C" {

extern int g_aiSpecialForcesActive;
extern char retail_source_path_001ecaf8[];
extern char g_aiSpecialForceUnitExpr[];
extern char g_aiSpecialForcesInitAssertFile[];
extern char g_aiSpecialForcesInitExpr[];
extern char g_aiSpecialForcesPtrAssertFile[];
extern char g_aiSpecialForcesPtrExpr[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall List_Prepend(void *list, int item);

struct AiSpecialForce {
    int header;
    int unitsList;
};

struct AiUnitRef {
    int reserved00;
    int unitId;
};

void __fastcall Ai_AddUnitToSpecialForce(AiSpecialForce *sf, AiUnitRef *unit)
{
    int unitId;

    if (unit == 0) {
        DR_ASSERT_FILE_AT(
            1759,
            retail_source_path_001ecaf8,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiSpecialForceUnitExpr,
            "unit");
    }
    unitId = unit->unitId;

    if (g_aiSpecialForcesActive == 0) {
        DR_ASSERT_FILE_AT(
            1723,
            g_aiSpecialForcesInitAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiSpecialForcesInitExpr,
            "special_forces_initialised");
    }

    if (sf == 0) {
        DR_ASSERT_FILE_AT(
            1724,
            g_aiSpecialForcesPtrAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiSpecialForcesPtrExpr,
            "sf");
    }

    List_Prepend(&sf->unitsList, unitId);
}

}

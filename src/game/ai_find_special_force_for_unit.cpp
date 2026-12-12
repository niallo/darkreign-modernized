#include "dr_types.h"
// Reconstruction of AI_FindSpecialForceForUnit (provisional_sub_8a5f0).
// Target span: RVA [0x8a5f0, 0x8a694) (164 bytes), source unit Ai.c (lines 1816-1824).
// Profile: vc42-squad.

#include "linklist.h"
#include "retail_strings.h"
#include "unit.h"

struct AiSpecialForce {
    int header;
    LinkList unitIds;
    int teamIndex;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);
int __fastcall List_Contains(LinkList *list, void *value);

extern LinkList g_aiSpecialForces;          // RVA 0x318a90
extern const char g_aiPartUnitExpression[]; // RVA 0x1ecb40 ("unit")
extern const char g_aiPartUnitAssertFile[]; // RVA 0x1ecb48 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiPartForceExpression[]; // RVA 0x1ecb68 ("sf")
extern const char g_aiPartForceAssertFile[]; // RVA 0x1ecb6c ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

AiSpecialForce *__fastcall AI_FindSpecialForceForUnit(SquadMember *unit) {
    AiSpecialForce *sf;
    int found;
    int i;

    if (!unit) {
        DR_ASSERT_FILE_AT(
            1816,
            g_aiPartUnitAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiPartUnitExpression,
            "unit");
    }

    found = 0;
    i = 0;
    while (i < g_aiSpecialForces.count && !found) {
        sf = (AiSpecialForce *)List_At(&g_aiSpecialForces, i);
        if (!sf) {
            DR_ASSERT_FILE_AT(
                1824,
                g_aiPartForceAssertFile,
                "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                g_aiPartForceExpression,
                "sf");
        }
        if ((int)unit->teamIndex == sf->teamIndex &&
            List_Contains(&sf->unitIds, (void *)(dr_iptr)unit->id)) {
            found = 1;
        }
        ++i;
    }

    return found ? sf : 0;
}
}

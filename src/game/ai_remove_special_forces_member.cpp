// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x8a500, 0x8a5e3) (227 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (lines 1795, 1824).
// Queue / provisional symbol provenance: provisional_sub_8a500.
// Local AiSpecialForce view matches src/ai_find_special_forces.cpp (unitIds LinkList at +0x04, teamIndex at +0x18).

#include "linklist.h"
#include "retail_strings.h"
#include "unit_full.h"

struct AiSpecialForce {
    int id;
    LinkList unitIds;
    int teamIndex;
};

extern "C" {
extern int g_aiGroupIterationTeam;              // RVA 0x1eb7f0
extern AiSpecialForce *g_aiCurrentSpecialForce; // RVA 0x1eb7f4
extern LinkList g_aiSpecialForces;              // RVA 0x318a90 (count at +0x08 -> 0x318a98)

extern const char g_aiRemoveSpecialForcesMemberUnitExpr[]; // RVA 0x1ecb18 ("unit")
extern const char g_aiRemoveSpecialForcesMemberUnitFile[]; // RVA 0x1ecb20 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiPartForceExpression[];               // RVA 0x1ecb68 ("sf")
extern const char g_aiPartForceAssertFile[];               // RVA 0x1ecb6c ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
Unit *__fastcall Unit_FindByIdAndTeam(int unitId, int teamIndex);
int __fastcall List_Contains(LinkList *list, void *value);
}

static inline AiSpecialForce *Ai_FindSpecialForceContainingUnitId(int unitId) {
    Unit *foundUnit = Unit_FindByIdAndTeam(unitId, -1);
    if (foundUnit) {
        int found = 0;
        AiSpecialForce *sf;
        for (int i = 0; i < g_aiSpecialForces.count && !found; ++i) {
            sf = static_cast<AiSpecialForce *>(List_At(&g_aiSpecialForces, i));
            if (!sf) {
                DR_ASSERT_FILE_AT(
                    1824,
                    g_aiPartForceAssertFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                    g_aiPartForceExpression, "sf");
            }
            if (sf->teamIndex == foundUnit->teamIndex &&
                List_Contains(&sf->unitIds, reinterpret_cast<void *>(foundUnit->id))) {
                found = 1;
            }
        }
        return found ? sf : 0;
    }
    return 0;
}

extern "C" void __fastcall Ai_RemoveSpecialForcesMember(Unit *unit) {
    if (!unit) {
        DR_ASSERT_FILE_AT(
            1795,
            g_aiRemoveSpecialForcesMemberUnitFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiRemoveSpecialForcesMemberUnitExpr, "unit");
    }

    int unitId = unit->id;
    AiSpecialForce *sf = Ai_FindSpecialForceContainingUnitId(unitId);
    if (sf) {
        List_RemoveFirst(&sf->unitIds, reinterpret_cast<void *>(unitId));
    }

    g_aiGroupIterationTeam = -1;
    g_aiCurrentSpecialForce = 0;
}

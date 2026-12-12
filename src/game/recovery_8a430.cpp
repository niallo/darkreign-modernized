#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA 0x8a430..0x8a4f4.
// Queue provenance: provisional_sub_8a430. Inferred Ai.c operation name.
#include "linklist.h"
#include "unit.h"
#include "retail_strings.h"

// Same partial layout used by ai_find_special_forces.cpp; no additional fields inferred.
struct AiSpecialForce {
    int id;
    LinkList unitIds;
    int teamIndex;
};
extern "C" {
extern LinkList g_aiSpecialForces;
extern int g_aiGroupIterationTeam;
extern AiSpecialForce *g_aiCurrentSpecialForce;
extern const char g_aiPartForceAssertFile[];
extern const char g_aiPartForceExpression[];
SquadMember *__fastcall Unit_FindByIdAndTeam(int unitId, int team);
int __fastcall List_Contains(LinkList *list, void *value);
void __fastcall Game_Assert(int line, const char *file, const char *expression);
}

extern "C" void __fastcall Ai_RemoveUnitIdFromSpecialForce(int unitId)
{
    AiSpecialForce *selected = 0;
    SquadMember *unit = Unit_FindByIdAndTeam(unitId, -1);
    if (unit) {
        int found = 0;
        int index;
        AiSpecialForce *force = 0;
        for (index = 0; index < g_aiSpecialForces.count && !found; ++index) {
            force = (AiSpecialForce *)List_At(&g_aiSpecialForces, index);
            if (!force)
                DR_ASSERT_FILE_AT(1824, g_aiPartForceAssertFile,
                    "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                    g_aiPartForceExpression, "sf");
            if (unit->teamIndex == force->teamIndex &&
                List_Contains(&force->unitIds, (void *)(dr_iptr)unit->id))
                found = 1;
        }
        selected = found ? force : 0;
    }
    if (selected)
        List_RemoveFirst(&selected->unitIds, (void *)(dr_iptr)unitId);
    g_aiGroupIterationTeam = -1;
    g_aiCurrentSpecialForce = 0;
}

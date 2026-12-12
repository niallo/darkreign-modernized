#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x8a6a0, 0x8a747).
// Queue provenance: provisional_sub_8a6a0. Original name unknown.
#include "linklist.h"
#include "unit.h"
#include "retail_strings.h"

// Same bounded view as the adjacent AI_FindSpecialForceForUnit recovery.
struct AiSpecialForce {
    int header;
    LinkList unitIds;
    int teamIndex;
};

extern "C" {
extern LinkList g_aiSpecialForces;
extern const char g_aiPartForceExpression[], g_aiPartForceAssertFile[];
SquadMember *__fastcall Unit_FindByIdAndTeam(int unitId, int team);
int __fastcall List_Contains(LinkList *list, void *value);
void __fastcall Game_Assert(int line, const char *file, const char *expression);

AiSpecialForce *__fastcall AI_FindSpecialForceByUnitId(int unitId) {
    SquadMember *unit = Unit_FindByIdAndTeam(unitId, -1);
    if (unit) {
        int found = 0;
        int index = 0;
        AiSpecialForce *force = 0;
        while (index < g_aiSpecialForces.count && !found) {
            force = (AiSpecialForce *)List_At(&g_aiSpecialForces, index);
            if (!force)
                DR_ASSERT_AT(1824, g_aiPartForceAssertFile, g_aiPartForceExpression, "sf");
            if ((int)unit->teamIndex == force->teamIndex &&
                List_Contains(&force->unitIds, (void *)(dr_iptr)unit->id))
                found = 1;
            ++index;
        }
        return found ? force : 0;
    }
    return 0;
}
}

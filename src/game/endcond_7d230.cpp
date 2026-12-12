// GOG 2.1.0.46 DKREIGN.EXE, RVA 0x7d230, span [0x7d230, 0x7d2cd) (157 bytes).
// Source unit: Endcond.c (queue symbol: sub_7d230).
// Semantic name: Endcond_MarkCriticalDestroyTargets (original symbol name unresolved).
// Recursively walks an Endcond condition tree to mark critical team-destroy
// buildings (RVA 0x7d1a0) and units (RVA 0x7d110) via GLL_Visit (RVA 0x6b2a0).

#include "genllist_types.h"

extern "C" {

typedef int (__fastcall *GenListVisitor)(int data, int index);

extern int __fastcall GLL_Visit(GenList *gll, GenListVisitor visit);
extern int __fastcall Endcond_MarkCriticalDestroyUnit(int unitId, int index);
extern int __fastcall Endcond_MarkCriticalDestroyBuilding(int buildingId, int index);

typedef struct EndcondConditionNode {
    short kind;
    short reserved;
    union {
        GenList *subconditions;
        struct EndcondConditionNode *child;
    } operand;
    int unusedParam;
    GenList *targetIds;
} EndcondConditionNode;

enum EndcondConditionKind {
    ENDCOND_KIND_AND = 0,
    ENDCOND_KIND_OR = 1,
    ENDCOND_KIND_NOT = 2,
    ENDCOND_KIND_WRAPPER_31 = 31,
    ENDCOND_KIND_WRAPPER_33 = 33,
    ENDCOND_KIND_CRIT_TEAM_DESTROY_BUILDING = 35,
    ENDCOND_KIND_CRIT_TEAM_DESTROY_UNIT = 36
};

int __fastcall Endcond_MarkCriticalDestroyTargets(EndcondConditionNode *node, int)
{
    switch (node->kind) {
    case ENDCOND_KIND_AND:
    case ENDCOND_KIND_OR:
        GLL_Visit(node->operand.subconditions,
                  (GenListVisitor)Endcond_MarkCriticalDestroyTargets);
        break;

    case ENDCOND_KIND_NOT:
    case ENDCOND_KIND_WRAPPER_31:
    case ENDCOND_KIND_WRAPPER_33:
        Endcond_MarkCriticalDestroyTargets(node->operand.child, 0);
        break;

    case ENDCOND_KIND_CRIT_TEAM_DESTROY_BUILDING:
        if (node->targetIds) {
            GLL_Visit(node->targetIds, Endcond_MarkCriticalDestroyBuilding);
        }
        break;

    case ENDCOND_KIND_CRIT_TEAM_DESTROY_UNIT:
        if (node->targetIds) {
            GLL_Visit(node->targetIds, Endcond_MarkCriticalDestroyUnit);
        }
        break;

    default:
        break;
    }

    return 0;
}

}

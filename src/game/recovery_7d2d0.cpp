// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7d2d0, 0x7d32f) (95 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c.
// Queue provenance: @Endcond_MarkTransitionCriticalDestroyTargets@8.
// Marks critical destroy targets referenced by a transition's root condition node.

#include "genllist_types.h"

extern "C" {

typedef int (__fastcall *GenListVisitor)(int data, int index);

extern int __fastcall GLL_Visit(GenList *gll, GenListVisitor visit);
extern int __fastcall Endcond_MarkCriticalDestroyTargets(struct EndcondConditionNode *node, int index);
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

typedef struct EndcondTransition {
    unsigned char pad00[0x10];
    EndcondConditionNode *condition;
} EndcondTransition;

enum EndcondConditionKind {
    ENDCOND_KIND_AND = 0,
    ENDCOND_KIND_OR = 1,
    ENDCOND_KIND_NOT = 2,
    ENDCOND_KIND_WRAPPER_31 = 31,
    ENDCOND_KIND_WRAPPER_33 = 33,
    ENDCOND_KIND_CRIT_TEAM_DESTROY_BUILDING = 35,
    ENDCOND_KIND_CRIT_TEAM_DESTROY_UNIT = 36
};

int __fastcall Endcond_MarkTransitionCriticalDestroyTargets(EndcondTransition *transition, int)
{
    EndcondConditionNode *node = transition->condition;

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

// Clean-room preservation recovery for GOG 2.1.0.46 DKREIGN.EXE
// Span: [0x7f700, 0x7f786) (134 bytes), queue symbol: sub_7f700
// Source unit: D:\Dev\Projects\DarkReign\Endcond.c (inferred from neighboring Endcond.c routines)
// Global: g_gameTick (RVA 0x3275bc)
// Callee: GLL_Visit (RVA 0x6b2a0)

#include "genllist_types.h"

extern "C" {

typedef int (__fastcall *GenListVisitor)(int data, int index);

extern int __fastcall GLL_Visit(GenList *gll, GenListVisitor visit);
extern unsigned int g_gameTick;

enum EndcondNodeType {
    ENDCOND_TYPE_AND = 0,
    ENDCOND_TYPE_OR = 1,
    ENDCOND_TYPE_NOT = 2,
    ENDCOND_TYPE_TIMER = 22,
    ENDCOND_TYPE_WRAPPER_31 = 31,
    ENDCOND_TYPE_WRAPPER_33 = 33
};

struct EndcondTimerData {
    unsigned int duration;
    unsigned int targetTick;
};

struct EndcondNode {
    short type;
    short reserved;
    union {
        GenList *children;
        EndcondNode *child;
        EndcondTimerData timer;
    } data;
};

int __fastcall Endcond_ResetTimerTree(EndcondNode *node, int index)
{
    (void)index;
    short type = node->type;

    if (type == ENDCOND_TYPE_TIMER) {
        node->data.timer.targetTick = node->data.timer.duration + g_gameTick;
    }

    switch (type) {
    case ENDCOND_TYPE_AND:
    case ENDCOND_TYPE_OR:
        GLL_Visit(node->data.children, (GenListVisitor)Endcond_ResetTimerTree);
        break;
    case ENDCOND_TYPE_NOT:
    case ENDCOND_TYPE_WRAPPER_31:
    case ENDCOND_TYPE_WRAPPER_33:
        Endcond_ResetTimerTree(node->data.child, 0);
        break;
    default:
        break;
    }

    return 0;
}

}

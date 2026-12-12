#include "dr_types.h"
/*
 * Recovery unit for GOG 2.1.0.46 DKREIGN.EXE RVA 0x7f790 (75 bytes).
 * Queue symbol: @provisional_sub_7f790@8
 * Semantic name: Endcond_ResetTimerNode
 */

extern "C" {

extern int g_gameTick;

int __fastcall Endcond_ResetTimerTree(void *node, void *unused);
void __fastcall GLL_Visit(void *list, int (__fastcall *visitor)(void *, void *));

struct EndcondTimerExpr {
    short kind;
    short pad02;
    void *childOrDuration;
    int deadline;
};

struct EndcondVisitWrapper {
    int reserved00;
    int reserved04;
    int reserved08;
    int reserved0c;
    EndcondTimerExpr *expr;
};

int __fastcall Endcond_ResetTimerNode(EndcondVisitWrapper *wrapper, void *unused)
{
    EndcondTimerExpr *expr = wrapper->expr;

    (void)unused;

    if (expr->kind == 0x16) {
        expr->deadline = (dr_iptr)expr->childOrDuration + g_gameTick;
    }

    switch (expr->kind) {
    case 0:
    case 1:
        GLL_Visit(expr->childOrDuration, Endcond_ResetTimerTree);
        return 0;
    case 2:
    case 31:
    case 33:
        Endcond_ResetTimerTree(expr->childOrDuration, 0);
        return 0;
    default:
        return 0;
    }
}

}

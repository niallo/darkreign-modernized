// LP64 override for src/genllist_visit.cpp (GLL_Visit).
// Preserves full 64-bit pointer/dr_iptr payload when invoking GenListVisitor.
#include "dr_types.h"
#include "genllist_types.h"
#define GLL_Check(gll, tailMatches) ( \
    ((gll)->pos >= 0) && \
    ((gll)->count + 1 >= (gll)->pos) && \
    ((gll)->pos != 0 || (gll)->curr == 0) && \
    ((gll)->pos != 1 || (gll)->head == (gll)->curr) && \
    ((gll)->count != (gll)->pos || (tailMatches)) && \
    ((gll)->count - (gll)->pos != -1 || (gll)->curr == 0) && \
    ((gll)->count == 0 || ((gll)->head != 0 && (gll)->tail != 0)) && \
    ((gll)->pos < 1 || (gll)->count < (gll)->pos || (gll)->curr != 0))

extern "C" {
extern const char gllNonNull425[], gllInvariant426[], gllInvariant431[];
extern const char retail_source_path_001e57a0[], retail_source_path_001e57dc[];
extern const char retail_source_path_001e5818[];

static inline int VisitInvariant(GenList *gll)
{
    return GLL_Check(gll, gll->tail == gll->curr);
}

typedef int (__fastcall *GenListVisitor)(dr_iptr data, int index);

int __fastcall GLL_Visit(GenList *gll, GenListVisitor visit)
{
    int sum = 0;
    if (!gll)
        Game_Assert(425, retail_source_path_001e57a0, gllNonNull425);
    if (!GLL_Check(gll, gll->tail == gll->curr))
        Game_Assert(426, retail_source_path_001e57dc, gllInvariant426);

    int index;
    GenListNode *node = gll->head;
    index = 1;
    for (; node; node = node->next)
        sum += visit(node->data, index++);

    if (!VisitInvariant(gll))
        Game_Assert(431, retail_source_path_001e5818, gllInvariant431);
    return sum;
}
}

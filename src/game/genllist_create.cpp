// GOG 2.1.0.46 engine RVA 0x6a200; original function name unknown.
#include "genllist_types.h"
// Explicit cursor/head snapshots preserve the invariant's two reads.
static inline int cursor_at_head(const GenList *gll)
{
    GenListNode *cursor = gll->curr;
    GenListNode *head = gll->head;
    return head == cursor;
}
static inline int invariant57(const GenList *gll)
{
    return ( 
    ((gll)->pos >= 0) && 
    ((gll)->count + 1 >= (gll)->pos) && 
    ((gll)->pos != 0 || (gll)->curr == 0) && 
    ((gll)->pos != 1 || cursor_at_head(gll)) && 
    ((gll)->count != (gll)->pos || (gll)->curr == (gll)->tail) && 
    ((gll)->count - (gll)->pos != -1 || (gll)->curr == 0) && 
    ((gll)->count == 0 || ((gll)->head != 0 && (gll)->tail != 0)) && 
    ((gll)->pos < 1 || (gll)->count < (gll)->pos || (gll)->curr != 0));
}
extern "C" {
extern const char gllInvariant57[];
extern const char retail_source_path_001e4e4c[];
GenList *__fastcall GLL_Create(void)
{
    GenList *gll = (GenList *)Game_Allocate(sizeof(GenList));
    if (!gll)
        return 0;
    gll->head = gll->curr = gll->tail = 0;
    gll->count = gll->pos = 0;
    if (!invariant57(gll))
        Game_Assert(57, retail_source_path_001e4e4c, gllInvariant57);
    return gll;
}
}

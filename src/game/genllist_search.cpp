#include "genllist_types.h"

// Retail loads tail before current in the count==position invariant.
#undef GLL_Invariant
#define GLL_Invariant(gll) ( \
    ((gll)->pos >= 0) && \
    ((gll)->count + 1 >= (gll)->pos) && \
    ((gll)->pos != 0 || (gll)->curr == 0) && \
    ((gll)->pos != 1 || (gll)->head == (gll)->curr) && \
    ((gll)->count != (gll)->pos || (gll)->tail == (gll)->curr) && \
    ((gll)->count - (gll)->pos != -1 || (gll)->curr == 0) && \
    ((gll)->count == 0 || ((gll)->head != 0 && (gll)->tail != 0)) && \
    ((gll)->pos < 1 || (gll)->count < (gll)->pos || (gll)->curr != 0))


static inline void searchCheck(GenList *list, int line, const char *path, const char *condition) {
    if (!GLL_Invariant(list)) Game_Assert(line, path, condition);
}
// Provisional identity. GOG 2.1.0.46 RVA 0x6b400; comparator and value
// use EDX and the first stack argument, respectively; retail returns with ret 4.
extern "C" {
extern const char searchList446[], searchPath446[];
extern const char searchInvariant447[], searchPath447[];
extern const char searchInvariant452[], searchPath452[];
typedef int (__fastcall *GenListCompare)(int data, int value);
int __fastcall provisional_Genllist_c_routine_at_0x6b400(
    GenList *gll, GenListCompare compare, int value)
{
    int result = -1;
    if (!gll)
        Game_Assert(446, searchPath446, searchList446);
    searchCheck(gll, 447, searchPath447, searchInvariant447);
    int count = 0;
    GenListNode *node = gll->head;
    while (node && result < 0) {
        result = compare(node->data, value);
        node = node->next;
        ++count;
    }
    searchCheck(gll, 452, searchPath452, searchInvariant452);
    return result == 0 ? count : 0;
}
}

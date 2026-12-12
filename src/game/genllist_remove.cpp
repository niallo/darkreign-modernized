// LP64 override for src/genllist_remove.cpp (GLL_Remove / provisional_sub_6a7a0).
// Returns full 64-bit dr_iptr instead of truncating node->data to 32-bit int.

#include "genllist.h"

extern "C" {
extern void __fastcall Game_FreeSlot(void *slot);
extern char retail_source_path_001e506c[], retail_source_path_001e50a8[];
extern char retail_source_path_001e50e0[], retail_source_path_001e511c[];
extern char retail_source_path_001e5158[], retail_source_path_001e5194[];
extern char removeList210[], removeInvariant211[], removeNonempty212[];
extern char removeOnLeft213[], removeOnRight214[], removeInvariant226[];

dr_iptr __fastcall provisional_sub_6a7a0(GenList *gll)
{
    if (!gll)
        Game_Assert(210, retail_source_path_001e506c, removeList210);
    if (!GLL_Invariant(gll))
        Game_Assert(211, retail_source_path_001e50a8, removeInvariant211);
    if (GLL_Empty(gll))
        Game_Assert(212, retail_source_path_001e50e0, removeNonempty212);
    if (!gll->pos)
        Game_Assert(213, retail_source_path_001e511c, removeOnLeft213);
    if (GLL_OffRight(gll))
        Game_Assert(214, retail_source_path_001e5158, removeOnRight214);

    GenListNode *node = gll->curr;
    dr_iptr data = node->data;
    if (node->prev)
        node->prev->next = node->next;
    else
        gll->head = node->next;
    if (node->next)
        node->next->prev = node->prev;
    else
        gll->tail = node->prev;
    gll->curr = node->next;
    --gll->count;
    Game_FreeSlot(&node);
    if (!GLL_Invariant(gll))
        Game_Assert(226, retail_source_path_001e5194, removeInvariant226);
    return data;
}
}

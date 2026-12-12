// LP64 override for src/genllist_destroy.cpp (GLL_Destroy).
// Accepts both 64-bit -1 and 32-bit 0xffffffff as the "free item via Game_FreeSlot" sentinel.

#include "dr_types.h"
#include "genllist_types.h"

extern "C" {
extern void __fastcall Game_FreeSlot(void *slot);
extern const char retail_assert_condition_001e4e74[];
extern const char retail_source_path_001e4e88[];

void __fastcall GLL_Destroy(GenList *gll, void (__fastcall *destroy)(void *))
{
    GenListNode *node;
    GenListNode *next;

    if (!gll)
        return;

    if (!GLL_Invariant(gll))
        Game_Assert(73, retail_source_path_001e4e88, retail_assert_condition_001e4e74);

    dr_uptr mode = reinterpret_cast<dr_uptr>(destroy);
    int freeData = (mode == static_cast<dr_uptr>(-1) || mode == 0xffffffffu);

    node = gll->head;
    while (node) {
        next = node->next;
        if (freeData) {
            Game_FreeSlot(&node->data);
        } else if (destroy != NULL) {
            destroy((void *)(dr_iptr)node->data);
        }
        Game_FreeSlot(&node);
        node = next;
    }

    Game_FreeSlot(&gll);
}
}

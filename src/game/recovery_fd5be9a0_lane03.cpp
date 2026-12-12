// GOG 2.1.0.46 DKREIGN.EXE; pass fd5be9a0, vc42-squad.
// Names describe observed operations; original names for these wrappers are unknown.
#include "linklist.h"
#include "genllist_types.h"
#include "unit_full.h"
#include "save_condition.h"

struct IntrusiveLinks { IntrusiveLinks *previous; IntrusiveLinks *next; };
struct IntrusiveListEnds { IntrusiveLinks *tail; IntrusiveLinks *head; };
struct ListCell { void *data; ListCell *next; ListCell *prev; };
struct UnitFreeListNode { SquadMember base; UnitFreeListNode *nextFree; };
struct StrengthCriteria { int kind; int reserved; int percentage; };
extern "C" {
extern UnitFreeListNode *free_units;
extern int allocated_units;
void __fastcall Game_FreeSlot(void *slot);
__declspec(dllimport) int __stdcall AIL_ms_count();
int __fastcall AI_StrengthWeaker(int team, int percentage);
int __fastcall AI_StrengthGreater(int team, int percentage);
int __fastcall Endcond_ResetTimerNode(int data, int index);
int __fastcall GLL_Visit(GenList *list, int (__fastcall *visitor)(int,int));

// RVA 0x647d0; queue provisional_sub_647d0. Payload follows two links.
void *__fastcall IntrusiveList_GetPayload(void *list, IntrusiveLinks *node) {
    if (list && node) return node + 1;
    return 0;
}
// RVA 0x65280; queue provisional_sub_65280. Payload pointer precedes no data reads.
void __fastcall IntrusiveList_UnlinkPayload(void *payload, IntrusiveListEnds *list) {
    if (payload) {
        IntrusiveLinks *node = ((IntrusiveLinks *)payload) - 1;
        if (node->next) node->next->previous = node->previous;
        if (node->previous) node->previous->next = node->next;
        if (list->tail == node) list->tail = node->next;
        if (list->head == node) list->head = node->previous;
    }
}
// RVA 0x71b30; queue provisional_sub_71b30. Signed Miles milliseconds / 10.
int __fastcall Timer_GetCentiseconds() { return AIL_ms_count() / 10; }
// RVA 0x72200; queue provisional_sub_72200. Same shared layout as Units_Reset.
void __fastcall Units_FreeUnusedRecords() {
    while (free_units) {
        UnitFreeListNode *next = free_units->nextFree;
        Game_FreeSlot(&free_units);
        free_units = next;
        allocated_units--;
    }
}
// RVAs 0x7eab0/0x7eac0; queue provisional_sub_7eab0/provisional_sub_7eac0.
int __fastcall Endcond_StrengthWeaker(int team, StrengthCriteria *criteria) {
    return AI_StrengthWeaker(team, criteria->percentage) != 0;
}
int __fastcall Endcond_StrengthGreater(int team, StrengthCriteria *criteria) {
    return AI_StrengthGreater(team, criteria->percentage) != 0;
}
// RVA 0x7f820; queue provisional_sub_7f820. Nullable list slot; visitor at 0x7f790.
void __fastcall Endcond_ResetTimerList(GenList **slot) {
    if (*slot) GLL_Visit(*slot, Endcond_ResetTimerNode);
}
// RVAs 0x81210/40/70/90; legacy @provisional_812xx@4.
// Save dispatch tags 0x6e UNITCLLNODE and 0x70 DATACLLNODE.
void __fastcall Save_RegisterUnitCllNode(ListCell *node) {
    Save_RegisterPointer(&node->data, node->data, 0x20);
    Save_RegisterPointer(&node->next, node->next, 0x6e);
    Save_RegisterPointer(&node->prev, node->prev, 0x6e);
}
void __fastcall Save_RegisterUnitCllHeader(LinkList *list) {
    Save_RegisterPointer(&list->cachedCell, list->cachedCell, 0x6e);
    Save_RegisterPointer(&list->head, list->head, 0x6e);
    Save_RegisterPointer(&list->tail, list->tail, 0x6e);
}
void __fastcall Save_RegisterDataCllNode(ListCell *node) {
    Save_RegisterPointer(&node->next, node->next, 0x70);
    Save_RegisterPointer(&node->prev, node->prev, 0x70);
}
void __fastcall Save_RegisterDataCllHeader(LinkList *list) {
    Save_RegisterPointer(&list->cachedCell, list->cachedCell, 0x70);
    Save_RegisterPointer(&list->head, list->head, 0x70);
    Save_RegisterPointer(&list->tail, list->tail, 0x70);
}
}

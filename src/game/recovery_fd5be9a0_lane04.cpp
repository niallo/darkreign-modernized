#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE saveget pointer-registration handlers.
// Semantic names replace queue provisional_<RVA> names; dispatch table tags
// identify record kinds. ECX receives the record; Save_RegisterPointer receives
// ECX slot, EDX value, and a callee-cleaned stack tag. No null guard in retail.
#include "save_condition.h"
#include "linklist.h"

// REGIONADJUST tag 0x49: only its leading REGION pointer is accessed here.
// This prefix does not assert the remaining record layout.
struct RegionAdjustmentPrefix { void *region; };

// RVA 0x813b0; queue @provisional_813b0@4.
extern "C" void __fastcall SaveGet_RegisterSquadCircularHeaderPointers(LinkList *list) {
    Save_RegisterPointer(&list->cachedCell, list->cachedCell, 0x7b);
    Save_RegisterPointer(&list->head, list->head, 0x7b);
    Save_RegisterPointer(&list->tail, list->tail, 0x7b);
}

// RVA 0x81580; queue @provisional_81580@4.
extern "C" void __fastcall SaveGet_RegisterConditionStateHeaderPointers(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x42);
    Save_RegisterPointer(&list->curr, list->curr, 0x42);
    Save_RegisterPointer(&list->tail, list->tail, 0x42);
}

// RVA 0x815b0; queue @provisional_815b0@4.
extern "C" void __fastcall SaveGet_RegisterConditionStateNodePointers(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x42);
    Save_RegisterPointer(&node->prev, node->prev, 0x42);
    Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x43);
}

// RVA 0x81680; queue @provisional_81680@4.
extern "C" void __fastcall SaveGet_RegisterConditionHeaderPointers(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x45);
    Save_RegisterPointer(&list->curr, list->curr, 0x45);
    Save_RegisterPointer(&list->tail, list->tail, 0x45);
}

// RVA 0x816b0; queue @provisional_816b0@4.
extern "C" void __fastcall SaveGet_RegisterConditionNodePointers(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x45);
    Save_RegisterPointer(&node->prev, node->prev, 0x45);
    Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x46);
}

// RVA 0x816e0; queue @provisional_816e0@4.
extern "C" void __fastcall SaveGet_RegisterConditionRecordPointers(ConditionRecord *record) {
    Save_RegisterPointer(&record->criteria, record->criteria, 0x58);
}

// RVA 0x816f0; queue @provisional_816f0@4.
extern "C" void __fastcall SaveGet_RegisterRegionHeaderPointers(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x93);
    Save_RegisterPointer(&list->curr, list->curr, 0x93);
    Save_RegisterPointer(&list->tail, list->tail, 0x93);
}

// RVA 0x81730; queue @provisional_81730@4.
extern "C" void __fastcall SaveGet_RegisterRegionNodePointers(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x93);
    Save_RegisterPointer(&node->prev, node->prev, 0x93);
    Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x5a);
}

// RVA 0x817c0; queue @provisional_817c0@4.
extern "C" void __fastcall SaveGet_RegisterRegionAdjustmentPointers(RegionAdjustmentPrefix *record) {
    Save_RegisterPointer(&record->region, record->region, 0x5a);
}

// RVA 0x81810; queue @provisional_81810@4.
extern "C" void __fastcall SaveGet_RegisterSetFlagNodePointers(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x98);
    Save_RegisterPointer(&node->prev, node->prev, 0x98);
    Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x99);
}

// RVA 0x81850; queue @provisional_81850@4.
extern "C" void __fastcall SaveGet_RegisterHaveSpecialForcesHeaderPointers(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x95);
    Save_RegisterPointer(&list->curr, list->curr, 0x95);
    Save_RegisterPointer(&list->tail, list->tail, 0x95);
}

// RVA 0x81890; queue @provisional_81890@4.
extern "C" void __fastcall SaveGet_RegisterHaveSpecialForcesNodePointers(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x95);
    Save_RegisterPointer(&node->prev, node->prev, 0x95);
    Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x96);
}


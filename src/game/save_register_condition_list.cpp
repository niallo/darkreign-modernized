#include "dr_types.h"
#include "save_condition.h"

/*
 * Save_RegisterConditionList (RVA 0x85060, 157 bytes, [0x85060, 0x850fd))
 * Existing binding: @Save_RegisterConditionList@4
 *
 * Registers a CONDITIONGLLHEADER (tag 0x44), its CONDITIONGLLNODE entries
 * (tag 0x45), each 80-byte CONDITION record (tag 0x46), its CRITERIA pointer
 * (tag 0x58), and recurses into SaveGet_RegisterEndConditionNode.
 */
extern "C" void __fastcall Save_RegisterConditionList(GenList *list) {
    GenListNode *node;

    Save_RegisterPointer(&list->head, list->head, 0x45);
    Save_RegisterPointer(&list->curr, list->curr, 0x45);
    Save_RegisterPointer(&list->tail, list->tail, 0x45);
    Save_RegisterBlock(0, list, 0x44, sizeof(GenList));

    for (node = list->head; node != NULL; node = node->next) {
        ConditionRecord *condition;

        Save_RegisterPointer(&node->next, node->next, 0x45);
        Save_RegisterPointer(&node->prev, node->prev, 0x45);
        Save_RegisterPointer(&node->data, (const void *)(dr_iptr)node->data, 0x46);
        Save_RegisterBlock(0, node, 0x45, sizeof(GenListNode));

        condition = (ConditionRecord *)(dr_iptr)node->data;
        Save_RegisterPointer(&condition->criteria, condition->criteria, 0x58);
        Save_RegisterBlock(0, condition, 0x46, sizeof(ConditionRecord));
        SaveGet_RegisterEndConditionNode(condition->criteria);
    }
}

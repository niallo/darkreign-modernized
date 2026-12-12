// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA [0x84e50, 0x8505d) (525 bytes), queue symbol: sub_84e50.
// Source unit: D:\Dev\Projects\DarkReign\saveget.c (error line 1849 / 0x739).
// Recursively registers an end-condition tree node (save tag 0x58, size 0x1c)
// and its owned sub-structures (child lists, child nodes, value lists, strings).

#include "save_condition.h"
#include <string.h>
#include "game_error.h"
#include "retail_strings.h"

static inline void registerEndConditionList(GenList *list) {
    GenListNode *cell;

    Save_RegisterPointer(&list->head, list->head, 0x66);
    Save_RegisterPointer(&list->curr, list->curr, 0x66);
    Save_RegisterPointer(&list->tail, list->tail, 0x66);
    Save_RegisterBlock(0, list, 0x65, sizeof(GenList));

    cell = list->head;
    while (cell) {
        Save_RegisterPointer(&cell->next, cell->next, 0x66);
        Save_RegisterPointer(&cell->prev, cell->prev, 0x66);
        Save_RegisterPointer(&cell->data, reinterpret_cast<void *>(cell->data), 0x58);
        Save_RegisterBlock(0, cell, 0x66, sizeof(GenListNode));
        SaveGet_RegisterEndConditionNode(reinterpret_cast<CriteriaNode *>(cell->data));
        cell = cell->next;
    }
}

static inline void registerEndConditionValueList(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x6c);
    Save_RegisterPointer(&list->curr, list->curr, 0x6c);
    Save_RegisterPointer(&list->tail, list->tail, 0x6c);
    Save_RegisterBlock(0, list, 0x6b, sizeof(GenList));

    for (GenListNode *cell = list->head; cell != 0; cell = cell->next) {
        Save_RegisterPointer(&cell->next, cell->next, 0x6c);
        Save_RegisterPointer(&cell->prev, cell->prev, 0x6c);
        Save_RegisterBlock(0, cell, 0x6c, sizeof(GenListNode));
    }
}

extern "C" void __fastcall SaveGet_RegisterEndConditionNode(CriteriaNode *node) {
    if (!node) {
        return;
    }

    SaveGet_RegisterCriteriaPointers(node);
    Save_RegisterBlock(0, node, 0x58, sizeof(CriteriaNode));

    switch (node->kind) {
    case 0:
    case 1:
        registerEndConditionList(static_cast<GenList *>(node->childSlot));
        break;
    case 2:
    case 31:
    case 33:
        SaveGet_RegisterEndConditionNode(static_cast<CriteriaNode *>(node->childSlot));
        break;
    case 5:
    case 6:
    case 19:
    case 27:
    case 30:
        if (static_cast<char *>(node->payloadSlot)) {
            Save_RegisterBlock(0, static_cast<char *>(node->payloadSlot), 0, strlen(static_cast<char *>(node->payloadSlot)) + 1);
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 35:
    case 36:
        registerEndConditionValueList(static_cast<GenList *>(node->payloadSlot));
        break;
    case 24:
        if (static_cast<char *>(node->childSlot)) {
            Save_RegisterBlock(0, static_cast<char *>(node->childSlot), 0, strlen(static_cast<char *>(node->childSlot)) + 1);
        }
        break;
    case 3:
    case 4:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 20:
    case 21:
    case 22:
    case 23:
    case 25:
    case 26:
    case 28:
    case 29:
    case 32:
    case 34:
        break;
    default:
        g_errorFile = DR_STR(g_saveGetEndCondErrorFile, "D:\\Dev\\Projects\\DarkReign\\saveget.c");
        g_errorLine = 1849;
        Game_Error(
            4,
            DR_STR(g_saveGetEndCondErrorFormat, "Endcondition node type %d invalid - cannot be saved."),
            node->kind);
        break;
    }
}

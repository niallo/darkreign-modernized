#include "game_error.h"
#include "unit_id_handle.h"

typedef struct UnitListNode UnitListNode;

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

typedef struct UnitList {
    unsigned count;
    UnitListNode *head;
    UnitListNode *tail;
} UnitList;

extern "C" {
extern void *__fastcall Game_Allocate(unsigned size);

UnitListNode *g_unitListFreeList = 0;
int g_unitListAllocatedCount = 0;

char g_unitListAllocFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitlist.c";
char g_unitListAllocCondition[] = "unitlistelem";

void __fastcall UnitList_Append(UnitList *list, dr_uptr field0, unsigned field4)
{
    UnitListNode *node;

    if (g_unitListFreeList != 0) {
        node = g_unitListFreeList;
        g_unitListFreeList = g_unitListFreeList->next;
    } else {
        node = (UnitListNode *)Game_Allocate(sizeof(UnitListNode));
        if (node == 0) {
            g_errorFile = g_unitListAllocFile;
            g_errorLine = 31;
            Game_Error(3, g_unitListAllocCondition);
        }
        g_unitListAllocatedCount++;
    }

    if (node != 0) {
        node->id.unit = (struct SquadMember *)field0;
        node->id.id = (int)field4;
        node->next = 0;
        if (list->tail != 0) {
            list->tail->next = node;
        } else {
            list->head = node;
        }
        list->tail = node;
        list->count++;
    }
}

void __fastcall UnitList_Init(UnitList *list)
{
    list->count = 0;
    list->tail = 0;
    list->head = 0;
}

}

#include "unitlist.h"

unsigned __fastcall UnitList_GetCount(const UnitList *list)
{
    return list->count;
}

void __fastcall UnitList_Clear(UnitList *list)
{
    UnitListNode *node = list->head;
    while (node != 0) {
        UnitListNode *next = node->next;
        UnitId_Clear(&node->id);
        node->next = g_unitListFreeList;
        g_unitListFreeList = node;
        node = next;
    }
    list->count = 0;
    list->tail = 0;
    list->head = 0;
}


extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
char g_unitListAppendListDest[] = "dest";
char g_unitListAppendListDestFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitlist.c";
char g_unitListAppendListSource[] = "source";
char g_unitListAppendListSourceFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitlist.c";
}

extern "C" unsigned __fastcall UnitList_AppendList(UnitList *dest, const UnitList *source)
{
    if (!dest)
        Game_Assert(223, g_unitListAppendListDestFile, g_unitListAppendListDest);
    if (!source)
        Game_Assert(224, g_unitListAppendListSourceFile, g_unitListAppendListSource);
    for (const UnitListNode *entry = source->head; entry != 0; entry = entry->next) {
        int id = entry->id.id;
        SquadMember *unit = entry->id.unit;
        UnitListNode *node;

        if (g_unitListFreeList != 0) {
            node = g_unitListFreeList;
            g_unitListFreeList = g_unitListFreeList->next;
        } else {
            node = (UnitListNode *)Game_Allocate(sizeof(UnitListNode));
            if (node == 0) {
                g_errorFile = g_unitListAllocFile;
                g_errorLine = 31;
                Game_Error(3, g_unitListAllocCondition);
            }
            g_unitListAllocatedCount++;
        }

        if (node != 0) {
            node->id.unit = unit;
            node->id.id = id;
            node->next = 0;
            if (dest->tail != 0) {
                dest->tail->next = node;
            } else {
                dest->head = node;
            }
            dest->tail = node;
            dest->count++;
        }
    }
    return source->count;
}

extern "C" void __fastcall UnitList_Reset(UnitList *list)
{
    UnitListNode *node = list->head;
    while (node != 0) {
        UnitListNode *next = node->next;
        UnitId_Clear(&node->id);
        node->next = g_unitListFreeList;
        g_unitListFreeList = node;
        node = next;
    }
    list->count = 0;
    list->tail = 0;
    list->head = 0;
}

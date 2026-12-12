#include "linklist.h"

struct ListCell {
    void *value;
    ListCell *next;
    ListCell *previous;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern char g_listCellNewCondition[];
extern char g_listCellNewFile[];
extern char g_listInitCondition[];
extern char g_listInitFile[];
extern char g_listCreateCondition[];
extern char g_listCreateFile[];
extern char g_listClearCondition[];
extern char g_listClearFile[];
extern char g_listDeleteCondition[];
extern char g_listDeleteFile[];
extern char g_listPrependCondition[];
extern char g_listPrependFile[];
extern char g_listAppendCondition[];
extern char g_listAppendFile[];
extern char g_listRemoveCellCondition[];
extern char g_listRemoveCellFile[];
extern char g_listRemoveFirstCondition[];
extern char g_listRemoveFirstFile[];
extern char g_listRemoveAllCondition[];
extern char g_listRemoveAllFile[];
extern char g_listAtCondition[];
extern char g_listAtFile[];
extern char g_listAtHeadCondition[];
extern char g_listAtHeadFile[];
extern char g_listAtNextCondition[];
extern char g_listAtNextFile[];
extern char g_listContainsCondition[];
extern char g_listContainsFile[];
extern char g_listCellAtCondition[];
extern char g_listCellAtFile[];
}

static inline ListCell *allocateCell() {
    ListCell *cell = static_cast<ListCell *>(Game_Allocate(sizeof(ListCell)));
    if (!cell)
        Game_Assert(39, g_listCellNewFile, g_listCellNewCondition);
    cell->value = 0;
    cell->next = 0;
    cell->previous = 0;
    return cell;
}

extern "C" ListCell *__fastcall List_AllocateCell() {
    return allocateCell();
}

static inline void clearListContents(LinkList *list) {
    list->count = 0;
    list->head = 0;
    list->tail = 0;
    list->cachedCell = 0;
}

extern "C" void __fastcall List_Init(LinkList *list) {
    if (!list)
        Game_Assert(68, g_listInitFile, g_listInitCondition);
    list->cachedIndex = -999;
    clearListContents(list);
}

extern "C" LinkList *__fastcall List_Create() {
    LinkList *list = static_cast<LinkList *>(Game_Allocate(sizeof(LinkList)));
    if (!list)
        Game_Assert(103, g_listCreateFile, g_listCreateCondition);
    if (!list)
        Game_Assert(68, g_listInitFile, g_listInitCondition);
    clearListContents(list);
    list->cachedIndex = -999;
    return list;
}

static inline void clearList(LinkList *list) {
    if (!list)
        Game_Assert(133, g_listClearFile, g_listClearCondition);
    for (int i = 0; i < list->count; ++i) {
        if (list->head) {
            ListCell *cell = list->head;
            list->head = list->head->next;
            Game_FreeSlot(&cell);
        }
    }
    clearListContents(list);
    list->cachedIndex = -999;
}

extern "C" void __fastcall List_Clear(LinkList *list) {
    clearList(list);
}

extern "C" void __fastcall List_Delete(LinkList *list) {
    if (!list)
        Game_Assert(175, g_listDeleteFile, g_listDeleteCondition);
    clearList(list);
    Game_FreeSlot(&list);
}

extern "C" ListCell *__fastcall List_Prepend(LinkList *list, void *value) {
    if (!list)
        Game_Assert(206, g_listPrependFile, g_listPrependCondition);
    ListCell *cell = allocateCell();
    cell->value = value;
    cell->previous = 0;
    cell->next = list->head;
    list->head = cell;
    if (!list->tail)
        list->tail = cell;
    list->cachedIndex = -999;
    if (cell->next)
        cell->next->previous = cell;
    ++list->count;
    return cell;
}

extern "C" ListCell *__fastcall List_Append(LinkList *list, void *value) {
    if (!list)
        Game_Assert(261, g_listAppendFile, g_listAppendCondition);
    ListCell *cell = allocateCell();
    cell->value = value;
    cell->previous = list->tail;
    cell->next = 0;
    list->tail = cell;
    if (!list->head)
        list->head = cell;
    list->cachedIndex = -999;
    if (cell->previous)
        cell->previous->next = cell;
    ++list->count;
    return cell;
}

extern "C" void __fastcall List_RemoveCell(LinkList *list, ListCell *cell) {
    if (!list)
        Game_Assert(311, g_listRemoveCellFile, g_listRemoveCellCondition);
    list->cachedIndex = -999;
    list->cachedCell = 0;
    if (list->head == cell) {
        if (list->tail == cell)
            list->tail = 0;
        list->head = cell->next;
        if (list->head)
            list->head->previous = 0;
    } else if (list->tail == cell) {
        list->tail = cell->previous;
        if (list->tail)
            list->tail->next = 0;
    } else {
        cell->previous->next = cell->next;
        if (cell->next)
            cell->next->previous = cell->previous;
    }
    Game_FreeSlot(&cell);
    --list->count;
}

static inline void removeFirst(LinkList *list, void *value) {
    int found = 0;
    if (!list)
        Game_Assert(377, g_listRemoveFirstFile, g_listRemoveFirstCondition);
    ListCell *cell = list->head;
    list->cachedIndex = -999;
    list->cachedCell = 0;
    while (cell && !found) {
        if (cell->value == value)
            found = 1;
        else
            cell = cell->next;
    }
    if (found)
        List_RemoveCell(list, cell);
}

extern "C" void __fastcall List_RemoveFirst(LinkList *list, void *value) {
    removeFirst(list, value);
}

extern "C" int __fastcall List_RemoveAll(LinkList *list, void *value) {
    ListCell *cell, *next;
    int removed;
    if (!list)
        Game_Assert(429, g_listRemoveAllFile, g_listRemoveAllCondition);
    removed = 0;
    cell = list->head;
    list->cachedIndex = -999;
    list->cachedCell = 0;
    while (cell) {
        next = cell->next;
        if (cell->value == value) {
            List_RemoveCell(list, cell);
            ++removed;
        }
        cell = next;
    }
    return removed;
}

extern "C" void *__fastcall List_At(LinkList *list, int index) {
    if (!list)
        Game_Assert(479, g_listAtFile, g_listAtCondition);
    if (index < 0 || index >= list->count)
        return 0;

    ListCell *cell;
    int delta = list->cachedIndex - index;
    if (delta == 1) {
        cell = list->cachedCell->previous;
    } else if (delta == -1) {
        cell = list->cachedCell->next;
    } else {
        cell = list->head;
        if (!cell)
            Game_Assert(496, g_listAtHeadFile, g_listAtHeadCondition);
        for (int i = 0; i < index; ++i) {
            cell = cell->next;
            if (!cell)
                Game_Assert(501, g_listAtNextFile, g_listAtNextCondition);
        }
    }
    list->cachedCell = cell;
    list->cachedIndex = index;
    return cell->value;
}

extern "C" int __fastcall List_Contains(LinkList *list, void *value) {
    if (!list)
        Game_Assert(537, g_listContainsFile, g_listContainsCondition);
    int count = list->count;
    if (!count)
        return 0;
    ListCell *cell = list->head;
    for (int i = 0; i < count; ++i) {
        if (cell->value == value)
            return 1;
        cell = cell->next;
    }
    return 0;
}

extern "C" ListCell *__fastcall List_CellAt(LinkList *list, int index) {
    if (!list)
        Game_Assert(578, g_listCellAtFile, g_listCellAtCondition);
    if (index < 0 || index >= list->count)
        return 0;

    const int &cached = list->cachedIndex;
    int delta = cached - index;
    if (delta == 1) {
        ListCell *cell = list->cachedCell->previous;
        list->cachedIndex = index;
        list->cachedCell = cell;
        return cell;
    }
    if (delta == -1) {
        ListCell *cell = list->cachedCell->next;
        list->cachedIndex = index;
        list->cachedCell = cell;
        return cell;
    }
    ListCell *cell;
    if (index == cached) {
        cell = list->cachedCell;
    } else {
        cell = list->head;
        for (int i = 0; i < index; ++i)
            cell = cell->next;
    }
    list->cachedIndex = index;
    list->cachedCell = cell;
    return cell;
}

extern "C" int __fastcall List_IndexOf(LinkList *list, void *value) {
    int index = 0;
    ListCell *cell = list->head;
    while (cell) {
        if (cell->value == value)
            return index;
        ++index;
        cell = cell->next;
    }
    return -1;
}

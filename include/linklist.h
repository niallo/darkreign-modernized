#pragma once

struct ListCell;

struct LinkList {
    int cachedIndex;
    ListCell *cachedCell;
    int count;
    ListCell *head;
    ListCell *tail;
};

extern "C" {
void __fastcall List_Init(LinkList *list);
void __fastcall List_Clear(LinkList *list);
ListCell *__fastcall List_Prepend(LinkList *list, void *value);
void __fastcall List_RemoveFirst(LinkList *list, void *value);
void *__fastcall List_At(LinkList *list, int index);
}

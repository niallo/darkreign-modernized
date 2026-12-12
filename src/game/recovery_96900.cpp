// Provenance: retail GOG 2.1.0.46 RVA 0x96900 (105 bytes), queue symbol provisional_sub_96900.
// Clears selected match entries, deletes unselected SquadMatchEntry items, and destroys
// the sorted match-entry pointer list.

#include <stddef.h>

#include "linklist.h"
#include "squad.h"

struct SortedPointerList {
    void **items;
    int count;
};

struct SquadMatcherState {
    unsigned char unknown00[0xd8];
    SortedPointerList *matchEntries;
    LinkList *selectedEntries;
};

extern "C" {
void __fastcall List_Clear(LinkList *list);
void *__fastcall SortedPointerList_Get(SortedPointerList *list, int index);
void __fastcall SortedPointerList_Destroy(SortedPointerList *list);

void __fastcall SquadMatcher_ClearEntries(SquadMatcherState *matcher) {
    if (matcher->matchEntries != NULL) {
        List_Clear(matcher->selectedEntries);
        for (int i = 0; i < matcher->matchEntries->count; ++i) {
            SquadMatchEntry *entry =
                (SquadMatchEntry *)SortedPointerList_Get(matcher->matchEntries, i);
            if (!entry->onSelectedList) {
                SquadMatchEntry_Delete(entry);
            }
        }
        SortedPointerList_Destroy(matcher->matchEntries);
        matcher->matchEntries = NULL;
    }
}
}

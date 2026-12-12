/*
 * Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x359e0 (85 bytes)
 * Queue symbol: provisional_sub_359e0
 */

struct GenericList {
    void *reserved0;
    void *reserved4;
    void *reserved8;
    int count;
    int currentIndex;
};

struct ListItemRecord {
    int reserved0;
    int reserved4;
    int itemId;
};

struct ListOwner {
    GenericList *list;
};

extern "C" {
void __fastcall provisional_sub_6ac30(GenericList *list);
ListItemRecord *__fastcall GLL_GetCurrentReference(GenericList *list);
void __fastcall provisional_sub_6ae90(GenericList *list);
}

extern "C" int __fastcall ListOwner_FindIndexById(ListOwner *owner, int targetId) {
    provisional_sub_6ac30(owner->list);
    while (owner->list->count >= owner->list->currentIndex) {
        if (owner->list->count == 0) {
            break;
        }
        ListItemRecord *item = GLL_GetCurrentReference(owner->list);
        if (item->itemId == targetId) {
            return owner->list->currentIndex - 1;
        }
        provisional_sub_6ae90(owner->list);
    }
    return -1;
}

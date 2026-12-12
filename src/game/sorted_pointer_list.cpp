extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void *__fastcall NR_ptr_vector(int first, int last);
void __fastcall NR_FreePointerVector(void *vector, int first, int last);
}

struct SortedPointerEntry {
    void *value;
    unsigned unknown04;
    double score;
};

struct SortedPointerList {
    SortedPointerEntry **entries;
    int count;
    int capacity;
};

static inline void freeSortedPointerEntry(SortedPointerEntry *entry) {
    Game_FreeSlot(&entry);
}

extern "C" SortedPointerList *__fastcall SortedPointerList_Create(int capacity) {
    SortedPointerList *list = static_cast<SortedPointerList *>(Game_Allocate(sizeof(SortedPointerList)));
    list->entries = static_cast<SortedPointerEntry **>(NR_ptr_vector(0, capacity - 1));
    list->count = 0;
    list->capacity = capacity;
    for (int i = 0; i < capacity; ++i)
        list->entries[i] = 0;
    return list;
}

extern "C" void __fastcall SortedPointerList_Destroy(SortedPointerList *list) {
    for (int i = 0; i < list->count; ++i) {
        SortedPointerEntry *entry = list->entries[i];
        freeSortedPointerEntry(entry);
    }
    NR_FreePointerVector(list->entries, 0, list->count - 1);
    Game_FreeSlot(&list);
}

extern "C" int __fastcall SortedPointerList_Insert(SortedPointerList *list, void *value, double score) {
    if (list->capacity <= list->count)
        return -1;

    SortedPointerEntry *entry = static_cast<SortedPointerEntry *>(Game_Allocate(sizeof(SortedPointerEntry)));
    entry->score = score;
    entry->value = value;

    int low = 0;
    int high = list->count - 1;
    while (high - low >= 0) {
        int middle = (low + high) / 2;
        if (score < list->entries[middle]->score)
            high = middle - 1;
        else
            low = middle + 1;
    }
    for (int i = list->count; i > low; --i)
        list->entries[i] = list->entries[i - 1];
    list->entries[low] = entry;
    ++list->count;
    return 0;
}

extern "C" void *__fastcall SortedPointerList_Get(const SortedPointerList *list, int index) {
    return list->entries[index]->value;
}

extern "C" void __fastcall SortedPointerList_Remove(SortedPointerList *list, int index) {
    SortedPointerEntry *entry = list->entries[index];
    freeSortedPointerEntry(entry);
    list->entries[index] = 0;
    for (int i = index; i < list->count; ++i)
        list->entries[i] = list->entries[i + 1];
    --list->count;
}

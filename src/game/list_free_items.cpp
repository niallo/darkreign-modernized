// LP64 override for src/list_free_items.cpp (ParseIt_Destroy, RVA 0x22250).
// Matches canonical LP64 ParseItSymbol layout (next at +56, not +48).

#include "linklist.h"

struct ParseField {
    int kind;
    char *name;
    int size;
    ParseField *next;
};

struct ParseRecord {
    char *name;
    int size;
    ParseField *fields;
    ParseRecord *next;
};

struct ParseEntry {
    int kind;
    char *name;
    void *data;
    int intValue;
    double doubleValue;
    void *record;
    int entryCount;
    int unused20;
    ParseEntry *next;
};

struct ParseContext {
    int reserved0;
    ParseEntry *entries;
    int reserved8;
    ParseRecord *records;
    LinkList items;
};

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
void __fastcall ParseIt_FreeEntryList(ParseEntry *entry);
void __fastcall ParseIt_FreeFieldList(ParseField *field);
void __fastcall ParseIt_FreeRecordList(ParseRecord *record);
}

static inline void freeFieldHead(ParseField *field) {
    ParseIt_FreeFieldList(field->next);
    if (field->name != 0) {
        Game_FreeSlot(&field->name);
    }
    Game_FreeSlot(&field);
}

static inline void freeRecordHead(ParseRecord *record) {
    if (record != 0) {
        ParseIt_FreeRecordList(record->next);
        if (record->name != 0) {
            Game_FreeSlot(&record->name);
        }
        if (record->fields != 0) {
            freeFieldHead(record->fields);
        }
        Game_FreeSlot(&record);
    }
}

static inline void freeEntryHead(ParseEntry *entry) {
    if (entry != 0) {
        ParseIt_FreeEntryList(entry->next);
        if (entry->name != 0) {
            Game_FreeSlot(&entry->name);
        }
        if (entry->data != 0) {
            Game_FreeSlot(&entry->data);
        }
        Game_FreeSlot(&entry);
    }
}

extern "C" void __fastcall ParseIt_Destroy(ParseContext *context) {
    void *item;
    int index;

    freeRecordHead(context->records);
    freeEntryHead(context->entries);

    for (index = context->items.count - 1; index >= 0; --index) {
        item = List_At(&context->items, index);
        Game_FreeSlot(&item);
    }

    List_Clear(&context->items);
    Game_FreeSlot(&context);
}

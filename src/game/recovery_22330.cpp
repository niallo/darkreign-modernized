// LP64 override for src/recovery_22330.cpp (ParseIt_FreeEntryList, RVA 0x22330).
// Matches canonical LP64 ParseItSymbol layout (next at +56, not +48).

struct ParseItEntry {
    int type;
    void *name;
    void *value;
    int intValue;
    double doubleValue;
    void *record;
    int entryCount;
    int unused20;
    ParseItEntry *next;
};

extern "C" void __fastcall Game_FreeSlot(void **slot);

extern "C" void __fastcall ParseIt_FreeEntryList(ParseItEntry *entry) {
    if (entry != 0) {
        ParseIt_FreeEntryList(entry->next);
        if (entry->name != 0) {
            Game_FreeSlot(&entry->name);
        }
        if (entry->value != 0) {
            Game_FreeSlot(&entry->value);
        }
        Game_FreeSlot((void **)&entry);
    }
}

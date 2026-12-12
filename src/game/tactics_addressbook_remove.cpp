// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x11640,0x116fa).
// Provisional name. One pointer-to-head argument in ECX; no stack arguments.
// Layout and unlink operation independently supported by src/tactics_addressbook.cpp.
struct AddressEntry {
    char name[64];
    char address[64];
    AddressEntry *next;
    AddressEntry *previous;
};
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_FreeSlot(void **slot);
extern const char addressEntryCondition[];
extern const char addressHeadCondition[];
extern const char retail_source_path_001c6a30[];
extern const char retail_source_path_001c6a58[];
}
static inline void unlinkAddress(AddressEntry *entry, AddressEntry **head)
{
    if (!entry)
        Game_Assert(3268, retail_source_path_001c6a30, addressEntryCondition);
    if (!*head)
        Game_Assert(3269, retail_source_path_001c6a58, addressHeadCondition);
    if (entry->previous)
        entry->previous->next = entry->next;
    if (entry->next)
        entry->next->previous = entry->previous;
    if (*head == entry)
        *head = entry->next;
    entry->next = 0;
    entry->previous = 0;
}

extern "C" void __fastcall provisional_sub_11640(AddressEntry **head)
{
    AddressEntry *entry = *head;
    while (entry) {
        AddressEntry *next = entry->next;
        unlinkAddress(entry, head);
        Game_FreeSlot((void **)&entry);
        entry = next;
    }
}

#include <string.h>
#include "game_error.h"

struct AddressEntry {
    char name[64];
    char address[64];
    AddressEntry *next;
    AddressEntry *previous;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
extern const char retail_source_path_001c69f8[];
extern const char addressBookLabel[];

void __fastcall Tactics_InsertAddress(AddressEntry **head, const char *name,
                                     const char *address)
{
    AddressEntry *previous = 0;
    AddressEntry *entry = *head;
    while (entry) {
        int byName = _stricmp(name, entry->name);
        int byAddress = strcmp(address, entry->address);
        if (byName < 0 || (byName == 0 && byAddress < 0))
            break;
        if (byName == 0 && byAddress == 0)
            return;
        previous = entry;
        entry = entry->next;
    }

    entry = (AddressEntry *)Game_Allocate(sizeof(AddressEntry));
    if (!entry) {
        g_errorFile = retail_source_path_001c69f8;
        g_errorLine = 3249;
        Game_Error(3, addressBookLabel);
    }
    entry->name[0] = 0;
    entry->address[0] = 0;
    entry->next = 0;
    strcpy(entry->name, name);
    strcpy(entry->address, address);

    entry->previous = previous;
    if (previous) {
        entry->next = previous->next;
        if (previous->next)
            previous->next->previous = entry;
        previous->next = entry;
    } else {
        entry->next = *head;
        if (*head)
            (*head)->previous = entry;
        *head = entry;
    }
}
}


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

extern "C" void __fastcall Tactics_RemoveAddress(AddressEntry **head,
                                                  const char *name,
                                                  const char *address)
{
    for (AddressEntry *entry = *head; entry; entry = entry->next) {
        if (!_stricmp(name, entry->name) && !strcmp(address, entry->address)) {
            unlinkAddress(entry, head);
            Game_FreeSlot((void **)&entry);
            return;
        }
    }
}

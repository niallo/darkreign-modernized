#include "win32_shims/windows.h"
#include <string.h>
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x46a30, 0x46ae1) (177 bytes).
// Loads entries from the [MultiPlayer.AddressBook] section of g_tacticsProfilePath
// and inserts each "name;address" pair into the address book linked list (slot_34f340).
// Caller at VA 0x51f948 (RVA 0x11f948) invokes with no arguments and ignores return value.

struct AddressEntry;

extern "C" {
extern char g_tacticsProfilePath[256];
extern AddressEntry *g_inetAddressBookHead; // RVA 0x34f340: head of MultiPlayer.AddressBook list
extern const char g_addressBookEmptyKeys[];     // RVA 0x1d6ffc: ""
extern const char g_addressBookSectionKeys[];   // RVA 0x1d7000: "MultiPlayer.AddressBook"
extern const char g_addressBookEmptyValue[];    // RVA 0x1d7018: ""
extern const char g_addressBookSectionValue[];  // RVA 0x1d701c: "MultiPlayer.AddressBook"
void __fastcall Tactics_InsertAddress(AddressEntry **head, const char *name,
                                      const char *address);
}

extern "C" void __fastcall Tactics_LoadAddressBook()
{
    char value[512];
    char keys[8192];

    if (!GetPrivateProfileStringA(
            DR_STR(g_addressBookSectionKeys, "MultiPlayer.AddressBook"),
            NULL,
            DR_STR(g_addressBookEmptyKeys, ""),
            keys, sizeof(keys), g_tacticsProfilePath)) {
        return;
    }

    char *key = keys;
    while (*key) {
        if (GetPrivateProfileStringA(
                DR_STR(g_addressBookSectionValue, "MultiPlayer.AddressBook"),
                key,
                DR_STR(g_addressBookEmptyValue, ""),
                value, sizeof(value), g_tacticsProfilePath)) {
            char *sep = strchr(value, ';');
            if (sep) {
                *sep = '\0';
                Tactics_InsertAddress(&g_inetAddressBookHead, value, sep + 1);
            }
        }
        key = strchr(key, '\0') + 1;
    }
}

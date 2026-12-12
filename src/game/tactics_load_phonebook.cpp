// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x46970, 0x46a21) (177 bytes).
// Loads multiplayer phonebook entries from the [MultiPlayer.PhoneBook] section
// of g_tacticsProfilePath, splitting each "name;address" value at ';' and
// inserting it into the phonebook list headed at slot_34f344 (0x34f344).
// Called from 0x51f94d immediately after the sibling AddressBook loader (0x46a30).
// Original function name (@Tactics_LoadPhoneBook@0) remains provisional.
#include "win32_shims/windows.h"
#include <string.h>
#include "retail_strings.h"

struct AddressEntry;

extern "C" {
extern char g_tacticsProfilePath[256];
extern AddressEntry *g_modemPhoneBookHead; // 0x34f344: head of multiplayer phonebook list
void __fastcall Tactics_InsertAddress(AddressEntry **head, const char *name, const char *address);

extern const char g_phoneBookKeysEmpty[];    // 0x1d6fc4: ""
extern const char g_phoneBookKeysSection[];  // 0x1d6fc8: "MultiPlayer.PhoneBook"
extern const char g_phoneBookEntryEmpty[];   // 0x1d6fe0: ""
extern const char g_phoneBookEntrySection[]; // 0x1d6fe4: "MultiPlayer.PhoneBook"

void __fastcall Tactics_LoadPhoneBook()
{
    char entry[512];
    char keys[8192];

    if (!GetPrivateProfileStringA(
            DR_STR(g_phoneBookKeysSection, "MultiPlayer.PhoneBook"),
            NULL,
            DR_STR(g_phoneBookKeysEmpty, ""),
            keys,
            sizeof(keys),
            g_tacticsProfilePath)) {
        return;
    }

    char *key = keys;
    while (*key) {
        if (GetPrivateProfileStringA(
                DR_STR(g_phoneBookEntrySection, "MultiPlayer.PhoneBook"),
                key,
                DR_STR(g_phoneBookEntryEmpty, ""),
                entry,
                sizeof(entry),
                g_tacticsProfilePath)) {
            char *separator = strchr(entry, ';');
            if (separator) {
                *separator = '\0';
                Tactics_InsertAddress(&g_modemPhoneBookHead, entry, separator + 1);
            }
        }
        key = strchr(key, '\0') + 1;
    }
}
}

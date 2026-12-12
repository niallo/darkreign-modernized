// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x46b80, 0x46c0d) (141 bytes).
// Saves multiplayer address book entries from g_inetAddressBookHead (0x34f340)
// to the [MultiPlayer.AddressBook] section of g_tacticsProfilePath.
// Counterpart of Tactics_LoadAddressBook (0x46a30).
// Queue placeholder: provisional_sub_46b80.
// Callers at VA 0x55318e and 0x5532eb invoke with no arguments and ignore return value.
#include "win32_shims/windows.h"
#include <stdio.h>
#include "retail_strings.h"

struct AddressEntry {
    char name[64];
    char address[64];
    AddressEntry *next;
};

extern "C" {
extern char g_tacticsProfilePath[256];
AddressEntry *g_inetAddressBookHead = {}; // RVA 0x34f340

extern const char g_addressBookClearEmpty[];    // RVA 0x1d7084: ""
extern const char g_addressBookClearSection[];  // RVA 0x1d7088: "MultiPlayer.AddressBook"
extern const char g_addressBookValueFormat[];   // RVA 0x1d70a0: "%s;%s"
extern const char g_addressBookKeyPrefix[];     // RVA 0x1d70a8: "AddressEntry"
extern const char g_addressBookKeyFormat[];     // RVA 0x1d70b8: "%s%02d"
extern const char g_addressBookWriteSection[];  // RVA 0x1d70c0: "MultiPlayer.AddressBook"

void __fastcall Tactics_SaveAddressBook()
{
    char key[64];
    char value[512];

    WritePrivateProfileStringA(
        DR_STR(g_addressBookClearSection, "MultiPlayer.AddressBook"),
        NULL,
        DR_STR(g_addressBookClearEmpty, ""),
        g_tacticsProfilePath);

    int index = 0;
    for (AddressEntry *entry = g_inetAddressBookHead; entry != NULL; entry = entry->next, ++index) {
        sprintf(value, DR_STR(g_addressBookValueFormat, "%s;%s"), entry->name, entry->address);
        sprintf(key, DR_STR(g_addressBookKeyFormat, "%s%02d"),
                DR_STR(g_addressBookKeyPrefix, "AddressEntry"), index);
        WritePrivateProfileStringA(
            DR_STR(g_addressBookWriteSection, "MultiPlayer.AddressBook"),
            key,
            value,
            g_tacticsProfilePath);
    }
}
}

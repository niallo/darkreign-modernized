// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x46af0, 0x46b7d) (141 bytes).
// Saves multiplayer phonebook entries from g_modemPhoneBookHead (0x34f344)
// to the [MultiPlayer.PhoneBook] section of g_tacticsProfilePath.
// Counterpart of Tactics_LoadPhoneBook (0x46970).
// Queue placeholder: provisional_sub_46af0.
// Callers at VA 0x56b24f and 0x56b3bb invoke with no arguments and ignore return value.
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
AddressEntry *g_modemPhoneBookHead = {}; // RVA 0x34f344

extern const char g_phoneBookClearEmpty[];    // RVA 0x1d7034: ""
extern const char g_phoneBookClearSection[];  // RVA 0x1d7038: "MultiPlayer.PhoneBook"
extern const char g_phoneBookValueFormat[];   // RVA 0x1d7050: "%s;%s"
extern const char g_phoneBookKeyPrefix[];     // RVA 0x1d7058: "PhoneEntry"
extern const char g_phoneBookKeyFormat[];     // RVA 0x1d7064: "%s%02d"
extern const char g_phoneBookWriteSection[];  // RVA 0x1d706c: "MultiPlayer.PhoneBook"

void __fastcall Tactics_SavePhoneBook()
{
    char key[64];
    char value[512];

    WritePrivateProfileStringA(
        DR_STR(g_phoneBookClearSection, "MultiPlayer.PhoneBook"),
        NULL,
        DR_STR(g_phoneBookClearEmpty, ""),
        g_tacticsProfilePath);

    int index = 0;
    for (AddressEntry *entry = g_modemPhoneBookHead; entry != NULL; entry = entry->next, ++index) {
        sprintf(value, DR_STR(g_phoneBookValueFormat, "%s;%s"), entry->name, entry->address);
        sprintf(key, DR_STR(g_phoneBookKeyFormat, "%s%02d"),
                DR_STR(g_phoneBookKeyPrefix, "PhoneEntry"), index);
        WritePrivateProfileStringA(
            DR_STR(g_phoneBookWriteSection, "MultiPlayer.PhoneBook"),
            key,
            value,
            g_tacticsProfilePath);
    }
}
}

// LP64 override for src/netsession_find_player_by_name.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x191e20, 0x191f8f) (367 bytes).
// Provisional symbol: provisional_sub_191e20 -> semantic name: NetSession_FindPlayerByName.
// Source path evidence: ActivLink\Net_session.c neighbor (0x191830..0x19338f).
// Caller evidence: 0x14b0f6, 0x14b52a, 0x160835, 0x160c5d pass player name in ECX
// and test the returned NetSessionPlayer* in EAX.
// Original symbol, helper names, and aggregate type names are provisional;
// field layouts and calling conventions follow observed retail accesses and callers.

#include <string.h>

typedef unsigned short NetPlayerId;
typedef unsigned int U32;

struct NetSessionPlayer {
    NetPlayerId playerId;
    unsigned short reserved;
    U32 state;
    char name[16];
    unsigned char address[10];
};

struct ActivListIterator {
    void *list;
    void *current;
    void *next;
    void *previous;
};

extern "C" {
extern char g_netSessionPlayerList[];                                      // 0x3140e8 (_g_netSessionPlayerList)
void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list); // 0x195ca0 (@ActivList_InitIterator@8)
NetSessionPlayer *__fastcall ActivList_First(ActivListIterator *it);       // 0x195cf0 (@ActivList_First@4)
NetSessionPlayer *__fastcall ActivList_Next(ActivListIterator *it);        // 0x195d50 (@ActivList_Next@4)
}

extern "C" NetSessionPlayer *__fastcall NetSession_FindPlayerByName(const char *name) {
    char targetName[256];
    char candidateName[256];
    char lower[] = "abcdefghijklmnopqrstuvwxyz";
    char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    ActivListIterator it;

    strcpy(targetName, name);
    for (char *p = targetName; *p != '\0'; ++p) {
        char *found = strchr(lower, *p);
        if (found != 0) {
            *p = upper[found - lower];
        }
    }

    ActivList_InitIterator(&it, g_netSessionPlayerList);
    NetSessionPlayer *entry = ActivList_First(&it);
    while (entry != 0) {
        strcpy(candidateName, entry->name);
        for (char *p = candidateName; *p != '\0'; ++p) {
            char *found = strchr(lower, *p);
            if (found != 0) {
                *p = upper[found - lower];
            }
        }
        if (strcmp(candidateName, targetName) == 0) {
            return entry;
        }
        entry = ActivList_Next(&it);
    }

    return 0;
}

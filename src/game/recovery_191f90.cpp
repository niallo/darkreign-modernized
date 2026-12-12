// LP64 override for src/recovery_191f90.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x191f90, 0x191fcb) (59 bytes).
// Existing binding: @NetSession_FindPlayerById@4.
// Source path evidence: ActivLink\Net_session.c neighbor (0x191830..0x19338f).
// Caller evidence: 0x18f3c0, 0x19066a pass player ID in CX and test the returned
// NetSessionPlayer* in EAX.
// Iterates g_netSessionPlayerList via ActivList_InitIterator/First/Next and returns
// the first entry whose playerId matches the requested ID, or 0 if not found.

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

NetSessionPlayer *__fastcall NetSession_FindPlayerById(NetPlayerId playerId) {
    ActivListIterator it;
    NetSessionPlayer *entry;

    ActivList_InitIterator(&it, g_netSessionPlayerList);
    entry = ActivList_First(&it);
    while (entry != 0) {
        if (entry->playerId == playerId) {
            return entry;
        }
        entry = ActivList_Next(&it);
    }

    return 0;
}
}

// LP64 override for src/netsession_update_pings.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x191c40, 0x191cae) (110 bytes).
// Provisional symbol: provisional_sub_191c40 -> semantic name: NetSession_UpdatePings.
// Source path evidence: ActivLink\Net_session.c neighbor (0x191830..0x19338f),
// sharing _g_netSessionPlayerList (0x3140e8), ActivList iterator helpers (0x195ca0,
// 0x195cf0, 0x195d50), and @Net_GetLocalPlayerId@0 (0x191d10).
// Caller evidence: 0x1342a7 and 0x15c969 call 0x191c40 with no arguments and ignore EAX.
// Original symbol, unbound global/callee names, and aggregate type names are provisional;
// field layouts and calling conventions follow observed retail accesses and callers.
// Compiled under vc42-omit-frame-pointer (/Oy) matching retail Net_session.c.

typedef unsigned short NetPlayerId;

struct NetSessionPlayer {
    NetPlayerId playerId;
    unsigned short reserved;
    int pingRetries;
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
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);           // 0x368830 (__imp__timeGetTime@0)

extern unsigned int g_netSessionLastPingTime;                             // 0x210b54 (_g_netSessionLastPingTime, proposed)
extern char g_netSessionPlayerList[];                                      // 0x3140e8 (_g_netSessionPlayerList)

void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list); // 0x195ca0 (@ActivList_InitIterator@8)
NetSessionPlayer *__fastcall ActivList_First(ActivListIterator *it);       // 0x195cf0 (@ActivList_First@4)
NetSessionPlayer *__fastcall ActivList_Next(ActivListIterator *it);        // 0x195d50 (@ActivList_Next@4)
NetPlayerId __fastcall Net_GetLocalPlayerId(void);                         // 0x191d10 (@Net_GetLocalPlayerId@0)
void __fastcall Net_SendPing(NetPlayerId playerId);                        // 0x18f0a0 (@Net_SendPing@4, proposed)
}

extern "C" void __fastcall NetSession_UpdatePings(void) {
    ActivListIterator it;

    if (timeGetTime() - g_netSessionLastPingTime >= 5000) {
        g_netSessionLastPingTime = timeGetTime();
        ActivList_InitIterator(&it, g_netSessionPlayerList);
        for (NetSessionPlayer *player = ActivList_First(&it);
             player != 0;
             player = ActivList_Next(&it)) {
            if (player->pingRetries < 10 && Net_GetLocalPlayerId() != player->playerId) {
                Net_SendPing(player->playerId);
                player->pingRetries++;
            }
        }
    }
}

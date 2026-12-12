// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1917f0, 0x191827) (55 bytes).
// Provisional symbol: sub_1917f0 -> semantic name: NetSession_ForEachPendingPlayer.
// Source unit evidence: ActivLink NetSession player-list helper (neighbors in
// D:\Dev\Projects\DarkReign\ActivLink\Net_session.c iterate g_netSessionPlayerList
// at RVA 0x3140e8 via ActivList_InitIterator/First/Next).
// Caller evidence: 0x15c916 passes callback 0x15cb20 in ECX and calls 0x1917f0;
// return value is ignored. Original symbol and aggregate type names are provisional;
// calling conventions follow observed retail call sites.

struct NetSessionPlayer;

struct ActivListIterator {
    void *list;
    void *current;
    void *next;
    void *previous;
};

typedef void (__fastcall *NetSessionPlayerCallback)(NetSessionPlayer *player);

extern "C" {
extern char g_netSessionPlayerList[];                                      // 0x3140e8 (_g_netSessionPlayerList)
void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list); // 0x195ca0 (@ActivList_InitIterator@8)
NetSessionPlayer *__fastcall ActivList_First(ActivListIterator *it);       // 0x195cf0 (@ActivList_First@4)
NetSessionPlayer *__fastcall ActivList_Next(ActivListIterator *it);        // 0x195d50 (@ActivList_Next@4)
}

extern "C" void __fastcall NetSession_ForEachPendingPlayer(NetSessionPlayerCallback callback) {
    ActivListIterator it;

    ActivList_InitIterator(&it, g_netSessionPlayerList);
    NetSessionPlayer *entry = ActivList_First(&it);
    while (entry) {
        callback(entry);
        entry = ActivList_Next(&it);
    }
}

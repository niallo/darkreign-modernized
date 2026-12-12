// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x18edd0, 0x18ee27) (87 bytes).
// Provisional inventory symbol: sub_18edd0 -> semantic name: Net_UnignorePlayer.
// Module evidence: sits in ActivLink/Net.c directly between 0x18ed60 (add to ignore list)
// and 0x18ee30 (Net_IsPlayerIgnored, @Net_IsPlayerIgnored@4), all iterating the ActivList
// at .data RVA 0x312f98 (g_netIgnoreList) and comparing 4-byte player keys via memcmp.
// Caller evidence: direct call at RVA 0x155e74 in mm_anet.cpp ("Unignore", "Unignoring %s")
// passes the 4-byte player key pointer in ECX.
// Original symbol, global list name, and parameter type name are provisional;
// calling convention (__fastcall, 1 arg in ECX, int return) and 4-byte key comparison
// follow observed retail instructions and caller/callee sites.

extern "C" {
#ifndef DR_PORT_NATIVE
int __cdecl memcmp(const void *lhs, const void *rhs, unsigned int count);
#endif

struct ActivListIterator {
    void *list;
    void *current;
    void *next;
    void *previous;
};

// Unbound .data global needing binding review:
extern char g_netIgnoreList[];                                              // 0x312f98 (_g_netIgnoreList)

// Bound ActivList helpers (List.c):
void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list);  // 0x195ca0 (@ActivList_InitIterator@8)
void *__fastcall ActivList_First(ActivListIterator *it);                    // 0x195cf0 (@ActivList_First@4)
void *__fastcall ActivList_Next(ActivListIterator *it);                     // 0x195d50 (@ActivList_Next@4)
void __fastcall ActivList_RemoveCurrent(ActivListIterator *it);             // 0x195e20 (@ActivList_RemoveCurrent@4)
}

extern "C" int __fastcall Net_UnignorePlayer(const void *playerKey) {
    ActivListIterator it;
    void *entry;

    ActivList_InitIterator(&it, g_netIgnoreList);
    entry = ActivList_First(&it);
    while (entry != 0) {
        if (memcmp(playerKey, entry, 4) == 0) {
            ActivList_RemoveCurrent(&it);
            return 1;
        }
        entry = ActivList_Next(&it);
    }
    return 0;
}

// Target: GOG 2.1.0.46 DKREIGN.EXE [0x18ed60, 0x18edcc) (108 bytes)
// Provisional symbol: sub_18ed60
// Provenance: ActivLink/Net.c player ignore-list insertion routine.
// Direct caller: RVA 0x155d98 (passes 4-byte player ignore key pointer from 0x191e00).
// Neighboring routines in the same list-operation cluster:
//   0x18ed60 Net_IgnorePlayer (add key to g_netIgnoreList if not present)
//   0x18edd0 (remove key from g_netIgnoreList)
//   0x18ee30 @Net_IsPlayerIgnored@4 (query g_netIgnoreList)
// Original symbol, list-global name, and iterator struct name are provisional;
// calling convention (__fastcall 1-arg returning int) and 4-byte key layout follow
// observed retail code and caller 0x155d98.

#include <string.h>

struct ActivListIterator {
    void *list;
    void *current;
    void *next;
    void *previous;
};

extern "C" {
// Claimed / bound symbols on origin/main:
void *__fastcall Game_Allocate(unsigned int size);                          // 0x26220 (@Game_Allocate@4)
void __fastcall ActivList_Append(void *list, void *entry);                  // 0x195c40 (@ActivList_Append@8)
void __fastcall ActivList_InitIterator(ActivListIterator *it, void *list);  // 0x195ca0 (@ActivList_InitIterator@8)
void *__fastcall ActivList_First(ActivListIterator *it);                    // 0x195cf0 (@ActivList_First@4)
void *__fastcall ActivList_Next(ActivListIterator *it);                     // 0x195d50 (@ActivList_Next@4)

// Unbound ActivLink/Net.c global (provisional name; RVA 0x312f98, .data BSS ActivList):
extern char g_netIgnoreList[];                                              // 0x312f98 (_g_netIgnoreList)
}

extern "C" int __fastcall Net_IgnorePlayer(const void *playerKey) {
    ActivListIterator it;
    void *entry;

    ActivList_InitIterator(&it, g_netIgnoreList);
    entry = ActivList_First(&it);
    while (entry != 0) {
        if (memcmp(playerKey, entry, 4) == 0) {
            return 0;
        }
        entry = ActivList_Next(&it);
    }

    entry = Game_Allocate(4);
    memcpy(entry, playerKey, 4);
    ActivList_Append(g_netIgnoreList, entry);
    return 1;
}

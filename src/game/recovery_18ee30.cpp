// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x18ee30, 0x18ee82) (82 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue symbol: @Net_IsPlayerIgnored@4 (ActivLink/Net.c).
// Compiler profile: vc42-omit-frame-pointer.

#include <string.h>

#pragma intrinsic(memcmp)

struct ActivList;

struct ActivListIterator {
    unsigned int words[4];
};

extern "C" {

extern ActivList g_netIgnoreList;                                                 // RVA 0x312f98
void __fastcall ActivList_InitIterator(ActivListIterator *iter, ActivList *list); // RVA 0x195ca0
void *__fastcall ActivList_First(ActivListIterator *iter);                        // RVA 0x195cf0
void *__fastcall ActivList_Next(ActivListIterator *iter);                         // RVA 0x195d50

int __fastcall Net_IsPlayerIgnored(const void *playerId) {
    ActivListIterator iter;
    void *entry;

    ActivList_InitIterator(&iter, &g_netIgnoreList);
    for (entry = ActivList_First(&iter); entry != 0; entry = ActivList_Next(&iter)) {
        if (memcmp(playerId, entry, 4) == 0) {
            return 1;
        }
    }

    return 0;
}

} // extern "C"

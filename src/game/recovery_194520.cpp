#include "state_views.h"
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x194520, 0x19453a) (26 bytes).
// Existing binding: @NetRound_PackLocalOrders@0.
// Packs local orders into g_netRoundLocalOrdersBuffer (0x314914, max 231 bytes) via
// NetRound_PackOrders (0x1946d0), stores packed byte count in g_netRoundLocalOrdersSize
// (0x314910), and returns 1.

extern "C" {
int __fastcall NetRound_PackOrders(void *dst, int maxSize);

int __fastcall NetRound_PackLocalOrders(void) {
    g_netRoundLocalOrdersSize = NetRound_PackOrders(g_netRoundLocalOrdersBuffer, 0xe7);
    return 1;
}
}

// LP64 override for src/orders_a72a0.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0xa72a0, 0xa72d7) (55 bytes).
// Queue symbol: @Orders_TryBeginSnapshot@0.
// Begins an orders snapshot if none is currently active: latches
// g_ordersSnapshotActive (RVA 0x30dae0), records g_ordersCurrentTick
// (RVA 0x30e1d0) into g_ordersSnapshotTick (RVA 0x30dae8), zeroes the
// 8-dword g_ordersSnapshotAckFlags array (RVA 0x30daf0), and returns 1.
// Returns 0 if a snapshot is already active.

#include <string.h>

extern "C" {
extern int g_ordersSnapshotActive;           // RVA 0x30dae0 (proposed binding)
extern unsigned int g_ordersSnapshotTick;   // RVA 0x30dae8 (proposed binding)
extern unsigned int g_ordersSnapshotAckFlags[8]; // RVA 0x30daf0 (proposed binding)
extern unsigned int g_ordersCurrentTick;    // RVA 0x30e1d0 (proposed binding)
}

extern "C" int __fastcall Orders_TryBeginSnapshot(void) {
    if (g_ordersSnapshotActive) {
        return 0;
    }
    g_ordersSnapshotTick = g_ordersCurrentTick;
    g_ordersSnapshotActive = 1;
    memset(g_ordersSnapshotAckFlags, 0, sizeof(g_ordersSnapshotAckFlags));
    return 1;
}

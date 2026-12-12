// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE, RVA 0x18e7a0 [0x18e7a0, 0x18e7ed) (77 bytes).
// Provisional inventory label: sub_18e7a0.
// Checks whether an active non-console player slot has a 132-byte (0x84) file/CRC
// sync record differing from the console slot's record.
// Returns 1 if the player's sync record mismatches the console slot, 0 otherwise.
//
// Retail data/callee provenance:
// - NetSlot_IsPlayer       -> @NetSlot_IsPlayer@4 (RVA 0x18ff00)
// - NetSlot_GetConsoleSlot -> @NetSlot_GetConsoleSlot@0 (RVA 0x190300)
// - g_netSlotSyncRecords   -> _g_netSlotSyncRecords (RVA 0x3130b8; legacy binding _provisional_records_3130b8)

#include <string.h>

namespace {
struct NetSlotSyncRecord {
    unsigned int words[33];
};
}

extern "C" int __fastcall NetSlot_IsPlayer(int slot);
extern "C" int __fastcall NetSlot_GetConsoleSlot(void);
extern "C" NetSlotSyncRecord g_netSlotSyncRecords[];

extern "C" int __fastcall NetSlot_HasSyncMismatch(int slot) {
    if (NetSlot_IsPlayer(slot) &&
        NetSlot_GetConsoleSlot() != slot &&
        memcmp(&g_netSlotSyncRecords[NetSlot_GetConsoleSlot()],
               &g_netSlotSyncRecords[slot],
               sizeof(NetSlotSyncRecord)) != 0) {
        return 1;
    }
    return 0;
}

// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18eba0, 0x18ec2c) (140 bytes).
// Provisional inventory symbol: sub_18eba0 (ActivLink/Net.c).
// Clears per-slot CD status receipt flags, records the local console slot's
// CD change/original/expansion status, and broadcasts a "DQ" (0x5144) query packet.
// Direct caller: 0x13d961 (MultiMenu/mm_chat.cpp).

#include <string.h>

#pragma intrinsic(memset)

struct NetSlotCdStatus {
    int cdChanged;      // +0x00 (RVA 0x313518 for slot 0)
    int hasOriginalCd;  // +0x04 (RVA 0x31351c for slot 0)
    int hasExpansionCd; // +0x08 (RVA 0x313520 for slot 0)
};

extern "C" {
extern int g_netSlotCdStatusReceived[8];         // RVA 0x3134d8 (unbound; proposed binding)
NetSlotCdStatus g_netSlotCdStatus[8] = {}; // RVA 0x313518 (unbound; proposed binding)
extern int g_hasExpansionCd;                 // RVA 0x34d6f8 (_g_hasExpansionCd)
extern int g_hasOriginalCd;                  // RVA 0x34d6fc (_g_hasOriginalCd)

int __fastcall NetSlot_GetConsoleSlot(void);                                // RVA 0x190300 (@NetSlot_GetConsoleSlot@0)
int __fastcall provisional_sub_d100(void);                                // RVA 0xd100 (claimed as @provisional_sub_d100@0)
void __fastcall Net_BroadcastPacket(const void *packet, unsigned int size); // RVA 0x18f310 (unbound; proposed binding)

void __fastcall Net_QueryCdStatus(void) {
    unsigned char packet[0x108];

    memset(g_netSlotCdStatusReceived, 0, sizeof(g_netSlotCdStatusReceived));
    g_netSlotCdStatusReceived[NetSlot_GetConsoleSlot()] = 1;
    g_netSlotCdStatus[NetSlot_GetConsoleSlot()].cdChanged = !provisional_sub_d100();
    g_netSlotCdStatus[NetSlot_GetConsoleSlot()].hasOriginalCd = g_hasOriginalCd;
    g_netSlotCdStatus[NetSlot_GetConsoleSlot()].hasExpansionCd = g_hasExpansionCd;

    *(unsigned short *)packet = 0x5144; // "DQ"
    Net_BroadcastPacket(packet, 2);
}
}

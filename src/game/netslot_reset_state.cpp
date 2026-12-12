// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18d670, 0x18d6ac) (60 bytes).
// Provisional symbol: sub_18d670 (ActivLink/Net.c).
// Resets the ActivLink ignore-list head (0x312f98), clears the 8-slot CRC/sync
// receipt flags (0x3134f8), and broadcasts a 2-byte "CQ" (0x5143) query packet
// via Net_BroadcastPacket (0x18f310).
// Observed direct caller: 0x13edd2 (0 args, return value unused).

#include <string.h>

struct NetIgnoreList {
    void *head;
};

struct NetPacketBuffer {
    unsigned short type;
    unsigned char payload[262];
};

extern "C" {
extern NetIgnoreList g_netIgnoreList;     // 0x312f98 (.data, ActivList head)
extern int g_netSlotSyncReceived[8];      // 0x3134f8 (.data, 8-slot sync flags)

int __fastcall Net_BroadcastPacket(const void *packet, unsigned int size); // 0x18f310

void __fastcall NetSlot_ResetState(void) {
    NetPacketBuffer packet;

    g_netIgnoreList.head = 0;
    memset(g_netSlotSyncReceived, 0, sizeof(g_netSlotSyncReceived));
    packet.type = 0x5143; // 'C', 'Q'
    Net_BroadcastPacket(&packet, 2);
}
}

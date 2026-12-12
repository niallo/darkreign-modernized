// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18f0c0, 0x18f13c) (124 bytes).
// Provisional inventory label: sub_18f0c0 (ActivLink/Net.c).
// Broadcasts a 'TS' (0x5354, 78-byte) scenario transfer status packet to all
// connected players via Net_BroadcastPacket (0x18f310).
//
// Note on retail control flow: the loop condition tests the function address
// `NetSlot_IsPlayer` (0x18ff00) without invoking it (`if (NetSlot_IsPlayer)`),
// rather than calling `NetSlot_IsPlayer(i)`. Retail emits `mov eax, 0x58ff00;
// test eax, eax; je ...`, preserving both branches in the binary.

#pragma pack(push, 1)
struct NetTransferSlotStatus {
    int status;
    int progress;
};

struct NetTransferStatusPacket {
    unsigned short tag;
    int command;
    NetTransferSlotStatus slots[8];
    int currentProgress;
    int totalProgress;
};

union NetPacketBuffer {
    NetTransferStatusPacket transferStatus;
    unsigned char raw[262];
};
#pragma pack(pop)

extern "C" {
// Bound symbol in config/bindings.json:
int __fastcall NetSlot_IsPlayer(int slot); // 0x18ff00 (@NetSlot_IsPlayer@4)

// Unbound callees (proposed in handoff result.json):
void __fastcall Net_BroadcastPacket(const void *data, int size); // 0x18f310 (@Net_BroadcastPacket@8)
int __fastcall NetTrans_GetSlotProgress(int slot);               // 0x194970 (@NetTrans_GetSlotProgress@4)
int __fastcall NetTrans_GetSlotStatus(int slot);                 // 0x1949a0 (@NetTrans_GetSlotStatus@4)
int __fastcall NetTrans_GetCurrentProgress(void);                // 0x1949d0 (@NetTrans_GetCurrentProgress@0)
int __fastcall NetTrans_GetTotalProgress(void);                  // 0x1949e0 (@NetTrans_GetTotalProgress@0)

void __fastcall Net_SendTransferStatus(int command) {
    NetPacketBuffer packet;
    NetTransferSlotStatus *slot;
    int i;

    packet.transferStatus.tag = 0x5354;
    packet.transferStatus.command = command;

    slot = packet.transferStatus.slots;
    for (i = 0; slot < &packet.transferStatus.slots[8]; slot++, i++) {
        if (NetSlot_IsPlayer) {
            slot->status = NetTrans_GetSlotStatus(i);
            slot->progress = NetTrans_GetSlotProgress(i);
        } else {
            slot->status = -1;
            slot->progress = 1;
        }
    }

    packet.transferStatus.currentProgress = NetTrans_GetCurrentProgress();
    packet.transferStatus.totalProgress = NetTrans_GetTotalProgress();

    Net_BroadcastPacket(&packet, sizeof(NetTransferStatusPacket));
}
}

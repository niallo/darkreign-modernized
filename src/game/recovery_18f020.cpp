// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x18f020, 0x18f096) (118 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue symbol: @Net_BroadcastLaunch@0 (ActivLink/Net.c).
// Compiler profile: vc42-omit-frame-pointer.

#pragma pack(push, 1)
struct NetSessionSettings {
    unsigned int words[7];
};

struct NetSlotInfo {
    unsigned int words[4];
};

struct NetLaunchPacket {
    unsigned short tag;
    unsigned int timerRate;
    NetSessionSettings settings;
    NetSlotInfo slots[8];
};

union NetPacketBuffer {
    NetLaunchPacket launch;
    unsigned char raw[262];
};
#pragma pack(pop)

extern "C" {

unsigned int __fastcall Timer_GetRate(void);                                  // RVA 0x193cf0
const NetSessionSettings *__fastcall NetSession_GetSettings(void);            // RVA 0x192240
const NetSlotInfo *__fastcall NetSlot_GetSlotInfo(int slot);                  // RVA 0x190260
int __fastcall Net_BroadcastPacket(const void *data, unsigned int size);      // RVA 0x18f310

void __fastcall Net_BroadcastLaunch(void) {
    NetPacketBuffer packet;
    int i;

    packet.launch.tag = 0x414c;
    packet.launch.timerRate = Timer_GetRate();
    packet.launch.settings = *NetSession_GetSettings();

    for (i = 0; i < 8; i++) {
        packet.launch.slots[i] = *NetSlot_GetSlotInfo(i);
    }

    Net_BroadcastPacket(&packet, sizeof(NetLaunchPacket));
}

} // extern "C"

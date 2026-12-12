// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18f790, 0x18f7da) (74 bytes).
// Provisional inventory symbol: sub_18f790 (ActivLink/Net.c).
// Called from the 'Compact Disc Req' handler (0x18cf3b) to reply with a 0x4144 ('DA')
// CD-status packet containing whether CD verification failed (!provisional_sub_d100())
// along with g_hasOriginalCd and g_hasExpansionCd.

#pragma pack(push, 1)
struct NetCdStatusPayload {
    int cdMissing;
    int hasOriginalCd;
    int hasExpansionCd;
};

struct NetCdStatusPacket {
    unsigned short type;
    union {
        NetCdStatusPayload cdStatus;
        unsigned char raw[260];
    } payload;
};
#pragma pack(pop)

extern "C" {
extern int g_hasOriginalCd;  // RVA 0x34d6fc (_g_hasOriginalCd)
extern int g_hasExpansionCd; // RVA 0x34d6f8 (_g_hasExpansionCd)

// RVA 0xd100 (legacy @provisional_sub_d100@0): checks whether the detected CD matches original/expansion media.
int __fastcall provisional_sub_d100(void);
// RVA 0x18f170 (@Net_SendPacket@12): sends a reliable packet to destId.
int __fastcall Net_SendPacket(unsigned short destId, const void *packet, unsigned int size);

void __fastcall NetSlot_SendCdStatus(unsigned short destId) {
    NetCdStatusPacket packet;

    packet.type = 0x4144;
    packet.payload.cdStatus.cdMissing = (provisional_sub_d100() == 0);
    packet.payload.cdStatus.hasOriginalCd = g_hasOriginalCd;
    packet.payload.cdStatus.hasExpansionCd = g_hasExpansionCd;
    Net_SendPacket(destId, &packet, sizeof(packet.type) + sizeof(NetCdStatusPayload));
}
}

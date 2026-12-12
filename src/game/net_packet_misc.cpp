// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE ActivLink/Net.c misc packet & flag routines:
// - RVA [0x18ed20, 0x18ed3c) (28 bytes): Net_ConsumeIllegalTogranChange (provisional sub_18ed20)
// - RVA [0x18f0a0, 0x18f0bf) (31 bytes): Net_SendPing (bound @Net_SendPing@4)
// - RVA [0x18f140, 0x18f16e) (46 bytes): Net_SendTransferResponse (provisional sub_18f140)
// - RVA [0x18f850, 0x18f87f) (47 bytes): Net_SendInfoResponse (provisional sub_18f850)
//
// Compiled under vc42-omit-frame-pointer (/Oy), matching retail ActivLink/Net.c.

#pragma pack(push, 1)
struct NetMiscPacket {
    unsigned short type;
    union {
        unsigned int currentRound;
        int transferResponse;
        unsigned char raw[260];
    } payload;
};
#pragma pack(pop)

extern "C" {
extern int g_netIllegalTogranChange; // RVA 0x20fb14 (_g_netIllegalTogranChange)

int __fastcall Net_SendPacket(unsigned short destId, const void *packet, unsigned int size); // RVA 0x18f170 (@Net_SendPacket@12)
unsigned short __fastcall NetSession_GetHostId(void);                                        // RVA 0x193080 (@NetSession_GetHostId@0)
unsigned int __fastcall NetRound_GetCurrentRound(void);                                      // RVA 0x193d20 (@NetRound_GetCurrentRound@0)

// RVA [0x18ed20, 0x18ed3c) (28 bytes); provisional sub_18ed20.
// Consumes and clears the illegal Togran setting change flag set by NetGame_HandleLaunch.
int __fastcall Net_ConsumeIllegalTogranChange(void) {
    if (g_netIllegalTogranChange) {
        g_netIllegalTogranChange = 0;
        return 1;
    }
    return 0;
}

// RVA [0x18f0a0, 0x18f0bf) (31 bytes); bound @Net_SendPing@4.
// Sends a 2-byte 'PI' (0x4950) ping packet to destId.
void __fastcall Net_SendPing(unsigned short destId) {
    NetMiscPacket packet;

    packet.type = 0x4950;
    Net_SendPacket(destId, &packet, sizeof(packet.type));
}

// RVA [0x18f140, 0x18f16e) (46 bytes); provisional sub_18f140.
// Sends a 6-byte 'TR' (0x5254) file transfer response packet to the session host.
void __fastcall Net_SendTransferResponse(int responseCode) {
    NetMiscPacket packet;

    packet.type = 0x5254;
    packet.payload.transferResponse = responseCode;
    Net_SendPacket(NetSession_GetHostId(), &packet, sizeof(packet.type) + sizeof(packet.payload.transferResponse));
}

// RVA [0x18f850, 0x18f87f) (47 bytes); provisional sub_18f850.
// Called from the 'Information Request' handler (0x18cf6b) to reply with a 6-byte
// 'IA' (0x4149) packet carrying the current network round number.
void __fastcall Net_SendInfoResponse(unsigned short destId) {
    NetMiscPacket packet;

    packet.type = 0x4149;
    packet.payload.currentRound = NetRound_GetCurrentRound();
    Net_SendPacket(destId, &packet, sizeof(packet.type) + sizeof(packet.payload.currentRound));
}
}

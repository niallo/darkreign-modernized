// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x18efc0, 0x18f01a) (90 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue symbol: @NetGame_SendRoundPacket@0 (ActivLink/Net.c).
// Compiler profile: vc42-omit-frame-pointer.

#pragma pack(push, 1)
struct NetRoundOrders {
    unsigned int size;
    unsigned int payload[58];
};

struct NetRoundPacket {
    unsigned short tag;
    unsigned int roundNumber;
    NetRoundOrders orders;
};

union NetPacketBuffer {
    NetRoundPacket round;
    unsigned char raw[262];
};
#pragma pack(pop)

extern "C" {

const NetRoundOrders *__fastcall NetRound_GetLocalOrders(void);                          // RVA 0x193d10 (proposed)
unsigned int __fastcall NetRound_GetCurrentRound(void);                                  // RVA 0x193d20
unsigned short __fastcall Net_GetLocalPlayerId(void);                                    // RVA 0x191d10
void __fastcall NetRound_ReceiveRound(unsigned short playerId, unsigned int roundNumber,
                                      const NetRoundOrders *orders);                     // RVA 0x194300
int __fastcall Net_BroadcastPacket(const void *data, unsigned int size);                 // RVA 0x18f310

void __fastcall NetGame_SendRoundPacket(void) {
    NetPacketBuffer packet;
    unsigned int size;

    packet.round.tag = 0x4f52;
    packet.round.orders = *NetRound_GetLocalOrders();
    packet.round.roundNumber = NetRound_GetCurrentRound();
    size = packet.round.orders.size;
    NetRound_ReceiveRound(Net_GetLocalPlayerId(), packet.round.roundNumber, &packet.round.orders);
    Net_BroadcastPacket(&packet, size + 10);
}

} // extern "C"

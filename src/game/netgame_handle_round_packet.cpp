// LP64 + arm64 UBSan-safe override for src/netgame_handle_round_packet.cpp (RVA 0x18f4a0..0x18f4ac).
// Copies from 2-byte-aligned NetPollPacket::payload into an aligned local NetRoundPacket.

#include <string.h>

typedef unsigned short NetPlayerId;

struct NetRoundData {
    unsigned int words[59];
};

struct NetRoundPacket {
    unsigned int round;
    NetRoundData data;
};

extern "C" {

void __fastcall NetRound_ReceiveRound(NetPlayerId playerId, unsigned int round, const NetRoundData *data);

void __fastcall NetGame_HandleRoundPacket(NetPlayerId playerId, const void *rawPacket) {
    NetRoundPacket pkt;
    memcpy(&pkt, rawPacket, sizeof(pkt));
    NetRound_ReceiveRound(playerId, pkt.round, &pkt.data);
}

}

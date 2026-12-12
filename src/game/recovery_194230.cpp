// GOG 2.1.0.46 DKREIGN.EXE [0x194230, 0x194243) (19 bytes).
// Provisional symbol: provisional_sub_194230 -> semantic name: NetPeer_RecordAck.
// Marks peerIndex as acknowledged in peer_ack_314a08 and records the round in peer_round_3148b8.

extern "C" {
extern int peer_ack_314a08[];   // 0x314a08
extern int peer_round_3148b8[]; // 0x3148b8

void __fastcall NetPeer_RecordAck(int peerIndex, int round) {
    peer_ack_314a08[peerIndex] = 1;
    peer_round_3148b8[peerIndex] = round;
}
}

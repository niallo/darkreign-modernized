// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18d590, 0x18d59b) (11 bytes).
// Provisional symbol: sub_18d590 (ActivLink/Net.c).
// Broadcasts a chat/status message by forwarding to Net_SendMessage (0x18d4c0)
// with destination ID 0 (broadcast).

extern "C" {
// Unbound ActivLink/Net.c callee at RVA 0x18d4c0 (logs "Sending Message to ID %d"
// and sends a 'CH' packet via Net_SendPacket).
int __fastcall Net_SendMessage(unsigned short destId, int messageType, const char *message);

int __fastcall Net_BroadcastMessage(int messageType, const char *message) {
    return Net_SendMessage(0, messageType, message);
}
}

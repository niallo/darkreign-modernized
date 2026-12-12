// Retail RVA: 0x18eb70 (34 B), profile: vc42-squad
// Legacy binding: @query_18eb70@0 -> @Net_BroadcastQuery@0

extern "C" {
void __fastcall Net_BroadcastPacket(void* packet, int length);

void __fastcall Net_BroadcastQuery() {
    unsigned char packet[0x108];
    *(unsigned short*)packet = 0x5149;
    Net_BroadcastPacket(packet, 2);
}
}

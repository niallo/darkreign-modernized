// GOG 2.1.0.46 DKREIGN.EXE [0x1941f0, 0x194228) (56 bytes).
// Legacy binding: @solo_1941f0@0 -> semantic name: Net_DisconnectAndShutdown.
// For each non-console active player slot (0..7), notifies Orders_EnqueueCommand60 with the slot's team,
// then leaves the session and shuts down networking.

extern "C" {
int __fastcall NetSlot_IsPlayer(int slot);         // 0x18ff00
int __fastcall NetSlot_GetConsoleSlot(void);       // 0x190300
signed char __fastcall NetSlot_GetTeam(int slot);  // 0x190760
void __fastcall Orders_EnqueueCommand60(int team);            // 0xd6190
void __fastcall NetSession_Leave(void);            // 0x190d60
void __fastcall Net_Done(void);                    // 0x18c9a0

void __fastcall Net_DisconnectAndShutdown(void) {
    int slot;

    for (slot = 0; slot < 8; ++slot) {
        if (NetSlot_IsPlayer(slot) && NetSlot_GetConsoleSlot() != slot) {
            Orders_EnqueueCommand60(NetSlot_GetTeam(slot));
        }
    }
    NetSession_Leave();
    Net_Done();
}
}

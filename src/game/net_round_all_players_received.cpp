// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x194480, 0x1944b6) (54 bytes).
// Existing binding: @NetRound_AllPlayersReceived@0.
// Loops over the 8 network slots; returns 1 if every active player slot has
// a non-zero entry in g_netRoundCurrentReceived, or 0 otherwise.

extern "C" {
int __fastcall NetSlot_IsPlayer(int slot); // RVA 0x18ff00
extern int g_netRoundCurrentReceived[8];   // RVA 0x314a30
}

extern "C" int __fastcall NetRound_AllPlayersReceived(void) {
    int slot = 0;
    int allReceived = 1;
    int done = 0;

    while (slot < 8 && !done) {
        if (NetSlot_IsPlayer(slot)) {
            if (!g_netRoundCurrentReceived[slot]) {
                allReceived = 0;
                break;
            }
        }
        ++slot;
    }
    return allReceived;
}

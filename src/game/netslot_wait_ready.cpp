// GOG 2.1.0.46 DKREIGN.EXE [0x18e3d0, 0x18e424) (84 bytes).
// Provisional inventory symbol: sub_18e3d0 (Net.c slot-ready wait loop).
// Polls the network for up to 30,000 ms until every active player slot (0..7)
// has its ready flag set in g_netSlotSyncReceived (0x3134f8).
// Returns 1 when all player slots are ready, or 0 on timeout.

extern "C" {
__declspec(dllimport) unsigned long __stdcall timeGetTime();
void __fastcall Net_Pump();                // 0x18caa0
int __fastcall NetSlot_IsPlayer(int slot); // 0x18ff00
extern int g_netSlotSyncReceived[8];              // 0x3134f8
}

extern "C" int __fastcall NetSlot_WaitReady() {
    unsigned long startTime;
    int slot;
    int allReady;

    allReady = 0;
    startTime = timeGetTime();

    while (!allReady && timeGetTime() - startTime < 30000) {
        allReady = 1;
        Net_Pump();
        for (slot = 0; slot < 8; ++slot) {
            if (NetSlot_IsPlayer(slot) && !g_netSlotSyncReceived[slot]) {
                allReady = 0;
            }
        }
    }

    return allReady;
}

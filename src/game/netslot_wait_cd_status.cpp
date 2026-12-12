// GOG 2.1.0.46 DKREIGN.EXE [0x18ec30, 0x18ec84) (84 bytes).
// Provisional symbol: sub_18ec30 (ActivLink\Net.c routine at 0x18ec30).
// Neighboring routine 0x18ec90 references D:\Dev\Projects\DarkReign\ActivLink\Net.c (0x20fc48)
// and NET_MAX_PLAYERS (8). Preceding routine 0x18eba0 clears g_netSlotCdStatusReceived[8]
// (0x3134d8), marks the local console slot ready, and broadcasts the 'DQ' status query.

extern "C" {
__declspec(dllimport) unsigned long __stdcall timeGetTime();

void __fastcall Net_Pump();              // 0x18caa0
int __fastcall NetSlot_IsPlayer(int slot); // 0x18ff00

extern int g_netSlotCdStatusReceived[8]; // 0x3134d8
}

extern "C" int __fastcall NetSlot_WaitCdStatus() {
    unsigned long startTime;
    int slot;
    int ready = 0;

    startTime = timeGetTime();

    while (timeGetTime() - startTime < 30000) {
        ready = 1;
        Net_Pump();
        for (slot = 0; slot < 8; slot++) {
            if (NetSlot_IsPlayer(slot) && !g_netSlotCdStatusReceived[slot]) {
                ready = 0;
            }
        }
        if (ready) {
            break;
        }
    }

    return ready;
}

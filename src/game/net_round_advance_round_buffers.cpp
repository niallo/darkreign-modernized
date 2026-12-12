// LP64 override for src/net_round_advance_round_buffers.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1944c0, 0x19451c) (92 bytes).
// Existing binding: @NetRound_AdvanceRoundBuffers@0 (D:\Dev\Projects\DarkReign\ActivLink\Net_round.c).
// Advances the multiplayer round counter and shifts the 8-slot per-player round buffers
// (236 bytes = 0xec per slot): previous <- current <- future, and transfers
// g_netRoundFutureReceived -> g_netRoundCurrentReceived while clearing g_netRoundFutureReceived.

extern "C" {

typedef struct NetRoundPlayerBuffer {
    unsigned int words[59]; // 59 * 4 = 236 (0xec) bytes per player slot
} NetRoundPlayerBuffer;

extern int rounds;                                      // RVA 0x314128
NetRoundPlayerBuffer g_netRoundCurrentData[8] = {};   // RVA 0x314130
NetRoundPlayerBuffer g_netRoundPreviousData[8] = {};  // RVA 0x314a58 (proposed binding)
NetRoundPlayerBuffer g_netRoundFutureData[8] = {};    // RVA 0x3151b8
extern int g_netRoundFutureReceived[8];                 // RVA 0x314898
extern int g_netRoundCurrentReceived[8];                // RVA 0x314a30

void __fastcall NetRound_AdvanceRoundBuffers(void)
{
    int i;
    rounds++;
    for (i = 0; i < 8; i++) {
        g_netRoundPreviousData[i] = g_netRoundCurrentData[i];
        g_netRoundCurrentData[i] = g_netRoundFutureData[i];
        g_netRoundCurrentReceived[i] = g_netRoundFutureReceived[i];
        g_netRoundFutureReceived[i] = 0;
    }
}

} // extern "C"

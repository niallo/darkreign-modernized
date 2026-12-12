// LP64 override for src/net_round_update_timing.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// Clean-room reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x194250, 0x1942f5) (165 bytes).
// Source unit: D:\Dev\Projects\DarkReign\ActivLink\Net_round.c
// Entry symbol: @NetRound_UpdateTimingAndResetTimeouts@0
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90

#include <string.h>

struct NetEventInfo {
    int type;
    int timedOutNodes[8];
};

extern "C" {

extern unsigned int rounds;                         // RVA 0x314128
extern unsigned int round_sum;                      // RVA 0x3148d8
extern int g_netRoundTimedOut[8];                   // RVA 0x3148e0
extern unsigned int g_netRoundLastWaitDuration;    // RVA 0x314900
extern unsigned int net_sum;                        // RVA 0x314904
extern unsigned int round_max;                      // RVA 0x314908
extern unsigned int net_min;                        // RVA 0x3149fc
extern unsigned int g_netRoundWaitStarted;         // RVA 0x314a00
extern unsigned int net_max;                        // RVA 0x314a28
extern unsigned int round_min;                      // RVA 0x314a2c
extern unsigned int g_netRoundPrevWaitStarted;     // RVA 0x31591c (proposed binding)

void __fastcall Igievnt_NotifyNetworkEvent(const NetEventInfo *info); // RVA 0xc0580
__declspec(dllimport) unsigned long __stdcall timeGetTime();          // RVA 0x368830

void __fastcall NetRound_UpdateTimingAndResetTimeouts()
{
    unsigned int roundTime;
    NetEventInfo event;

    g_netRoundPrevWaitStarted = g_netRoundWaitStarted;
    g_netRoundWaitStarted = timeGetTime();
    roundTime = g_netRoundWaitStarted - g_netRoundPrevWaitStarted;

    memset(g_netRoundTimedOut, 0, sizeof(g_netRoundTimedOut));

    event.type = 2;
    Igievnt_NotifyNetworkEvent(&event);

    if (rounds > 10) {
        round_sum += roundTime;
        round_min = (round_min < roundTime) ? round_min : roundTime;
        round_max = (round_max > roundTime) ? round_max : roundTime;

        net_sum += g_netRoundLastWaitDuration;
        // Retail compares g_netRoundLastWaitDuration against round_min/round_max
        // (likely a copy-paste bug in original Net_round.c).
        net_min = (round_min < g_netRoundLastWaitDuration) ? round_min : g_netRoundLastWaitDuration;
        net_max = (round_max > g_netRoundLastWaitDuration) ? round_max : g_netRoundLastWaitDuration;
    }
}

}

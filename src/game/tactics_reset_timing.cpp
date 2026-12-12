// Reconstruction of decoded GOG 2.1.0.46 DKREIGN.EXE
// RVA [0x110b0, 0x1117b) (203 bytes) from Tftact.c (Tactics module).
// Semantic symbol: @Tactics_ResetTiming@4 (formerly @provisional_sub_110b0@4).
//
// Refreshes tactics timing state when g_gameSpeed has changed, and when
// resetNetRound is non-zero recomputes g_gameTickStep from Timer_GetRate()
// and resets the net-round timing/phase counters.

extern "C" {
unsigned __fastcall Timer_ReadMilliseconds(); // RVA 0x71b40
unsigned __fastcall Timer_GetRate();          // RVA 0x193cf0

extern int g_gameSpeed;                       // RVA 0x34f28c
extern int g_tacticsLastGameSpeed;            // RVA 0x1c54d4
extern unsigned g_gameTickStep;               // RVA 0x34d6c0
extern int g_tacticsTimingInterval;           // RVA 0x34d6c4
extern int g_tacticsTimingInc;                // RVA 0x34d6cc
extern unsigned g_gameLastTick;               // RVA 0x34d6d0
extern int g_tacticsTimingStart;              // RVA 0x34d6d4 (legacy _provisional_timing_start_34d6d4)
extern int g_tacticsTimingPhase;              // RVA 0x34d6d8 (legacy _provisional_timing_phase_34d6d8)
extern int g_tacticsNetRoundWaiting;          // RVA 0x34d6dc
extern int g_tacticsNetRoundSendOrders;       // RVA 0x34d6e0
extern int g_tacticsNetRoundActive;           // RVA 0x34d6e4
extern int g_tacticsNetRoundReady;            // RVA 0x34d6e8
}

// Under vc42-squad (/O2 /G5), non-volatile reads of g_gameSpeed across the
// Timer_GetRate() calls are hoisted into callee-saved ESI; retail reloads
// g_gameSpeed from memory at each division/multiply, matching Tactics_SetGameSpeed.
extern "C" void __fastcall Tactics_ResetTiming(unsigned char resetNetRound) {
    unsigned now = Timer_ReadMilliseconds();
    if (g_tacticsLastGameSpeed != g_gameSpeed) {
        g_tacticsLastGameSpeed = g_gameSpeed;
        g_gameLastTick = now;
        g_tacticsTimingInc = 10;
        g_tacticsTimingInterval = 1000 / *(volatile int *)&g_gameSpeed;
    }

    if (resetNetRound) {
        if (Timer_GetRate() * *(volatile int *)&g_gameSpeed / 1000 < 1) {
            g_gameTickStep = 1;
        } else {
            g_gameTickStep = Timer_GetRate() * *(volatile int *)&g_gameSpeed / 1000;
        }
        g_tacticsTimingPhase = 0;
        g_tacticsTimingStart = 0;
        g_tacticsNetRoundWaiting = 1;
        g_tacticsNetRoundSendOrders = 1;
        g_tacticsNetRoundActive = 1;
        g_tacticsNetRoundReady = 0;
        g_tacticsTimingInc = 10;
        g_tacticsTimingInterval = 1000 / *(volatile int *)&g_gameSpeed;
    }
}

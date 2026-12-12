// LP64 override for src/net_round_poll_status.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x193ac0..0x193bcb (267 bytes).
// ActivLink/Net_round.c (line 220 diagnostic context): round status poller.
// Compiled with profile vc42-omit-frame-pointer (retail omits the EBP frame
// pointer and uses EBP as a general-purpose loop counter).

#include "game_report.h"
#include "retail_strings.h"

extern "C" {

extern const char g_netRoundSourcePath[];      // RVA 0x2113d8: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c"
extern const char g_netRoundQuitRuncodeMsg[];  // RVA 0x2114b0: "Multi-Player quit runcode set to %d"

extern int g_netRoundWaiting;                  // RVA 0x314890
extern unsigned int g_netRoundLastWaitDuration; // RVA 0x314900
extern unsigned int g_netRoundWaitStarted;    // RVA 0x314a00
extern int g_netRoundQuitPending;              // RVA 0x314a50
extern int g_netRoundQuitRunMode;              // RVA 0x315918
extern int g_runMode;                          // RVA 0x34e60c

void __fastcall NetRound_UpdateTimingAndResetTimeouts(); // RVA 0x194250
void __fastcall NetRound_AdvanceRoundBuffers();          // RVA 0x1944c0
int __fastcall NetRound_PackLocalOrders();               // RVA 0x194520
void __fastcall NetGame_SendRoundPacket();               // RVA 0x18efc0
int __fastcall NetRound_AllPlayersReceived();            // RVA 0x194480
int __fastcall NetRound_GetCurrentRound();               // RVA 0x193d20
void __fastcall NetRound_ExecuteOrders();                // RVA 0x194540
int __fastcall NetSession_ConsumePlayerLeftFlag();       // RVA 0x1927a0
int __fastcall NetSlot_IsPlayer(int slot);               // RVA 0x18ff00
void __fastcall Net_Done();                              // RVA 0x18c9a0

__declspec(dllimport) unsigned long __stdcall timeGetTime(); // RVA 0x368830

int __fastcall NetRound_PollStatus(int *sendOrders)
{
    int gameEnded;
    int playerLeft;

    playerLeft = 0;
    gameEnded = 0;

    if (*sendOrders) {
        NetRound_UpdateTimingAndResetTimeouts();
        NetRound_AdvanceRoundBuffers();
        NetRound_PackLocalOrders();
        NetGame_SendRoundPacket();
        *sendOrders = 0;
        g_netRoundWaiting = 1;
    }

    if (NetRound_AllPlayersReceived() && g_netRoundWaiting) {
        NetRound_GetCurrentRound();
        g_netRoundLastWaitDuration = timeGetTime() - g_netRoundWaitStarted;

        if (g_netRoundQuitPending) {
            g_reportFile = DR_STR(g_netRoundSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c");
            g_reportLine = 220;
            Game_Report(
                4,
                DR_STR(g_netRoundQuitRuncodeMsg, "Multi-Player quit runcode set to %d"),
                g_netRoundQuitRunMode);
            g_runMode = g_netRoundQuitRunMode;
        }

        NetRound_ExecuteOrders();
        g_netRoundWaiting = 0;
    }

    if (NetSession_ConsumePlayerLeftFlag()) {
        int slot;
        int activePlayers;

        playerLeft = 1;
        activePlayers = 0;
        for (slot = 0; slot < 8; ++slot) {
            if (NetSlot_IsPlayer(slot)) {
                ++activePlayers;
            }
        }

        if (activePlayers < 2) {
            gameEnded = 1;
            Net_Done();
        }
    }

    return (!gameEnded ? 1 : 0) | (g_netRoundWaiting ? 2 : 0) | (playerLeft ? 4 : 0);
}

}

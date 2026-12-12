// LP64 override for src/netround_check_timeouts.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE RVA 0x193d90, formerly provisional_sub_193d90.
// Net_round.c:373,400,409 identifies NET_ROUND_trouble in its diagnostic.
// Semantic names below are proposed aliases; retail operand RVAs are in result.json.
#include "retail_strings.h"
#include "game_report.h"
#include <string.h>

// No shared declaration exists. Callee 0xc0580 dispatches on kind at +0;
// kind 0 reads eight timedOut flags at +4; kind 1 never reads that payload.
// Original type/name are unknown. Parent should promote this source-backed layout.
struct NetTimeoutEvent {
    int kind;
    int timedOut[8];
};
extern "C" {
extern const char g_netRoundSourcePath[];
extern const char g_netRoundNotMultiplayerMessage[];
extern const char g_netRoundTimeoutMessage[];
extern const char g_netRoundHostTimeoutMessage[];
extern const char g_netRoundSlaveTimeoutMessage[];
extern int g_netRoundTimedOut[8];
extern int g_netRoundCurrentReceived[8];
extern unsigned int g_netRoundWaitStarted;
int __fastcall NetSession_IsActive();
int __fastcall NetSlot_IsPlayer(int slot);
int __fastcall NetSlot_GetConsoleSlot();
const char *__fastcall NetSlot_GetPlayerName(int slot);
int __fastcall NetSession_ConsoleIsHost();
void __cdecl Debug_Log(const char *format, ...);
void __fastcall Igievnt_NotifyNetworkEvent(NetTimeoutEvent *event);
__declspec(dllimport) unsigned long __stdcall timeGetTime();

#define NET_ROUND_CONTEXT(line) \
    (g_reportFile = DR_STR(g_netRoundSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c"), g_reportLine = (line))

void __fastcall NetRound_CheckTimeouts() {
    NetTimeoutEvent event;
    if (!NetSession_IsActive()) {
        NET_ROUND_CONTEXT(373);
        Game_Report(0x1000, DR_STR(g_netRoundNotMultiplayerMessage, "Call to NET_ROUND_trouble when not in multiplayer"));
        return;
    }
    for (int slot = 0; slot < 8; ++slot) {
        if (!NetSlot_IsPlayer(slot))
            continue;
        int consoleSlot = NetSlot_GetConsoleSlot();
        unsigned int waitStarted = g_netRoundWaitStarted;
        if (consoleSlot == slot || g_netRoundTimedOut[slot] || g_netRoundCurrentReceived[slot])
            continue;
        // Pinned 32-bit unsigned int: modulo subtraction, strict unsigned >.
        if (timeGetTime() - waitStarted <= 10000UL)
            continue;
        g_netRoundTimedOut[slot] = 1;
        Debug_Log(DR_STR(g_netRoundTimeoutMessage, "Timeout waiting for round from %s"), NetSlot_GetPlayerName(slot));
        if (NetSession_ConsoleIsHost()) {
            event.kind = 0;
            memcpy(event.timedOut, g_netRoundTimedOut, sizeof(event.timedOut));
            NET_ROUND_CONTEXT(400);
            Game_Report(0x1000, DR_STR(g_netRoundHostTimeoutMessage, "NET TIMEOUT: CREATOR NEW"));
        } else {
            event.kind = 1;
            // Retail leaves payload alone on this path. Kind 1 ignores it.
            NET_ROUND_CONTEXT(409);
            Game_Report(0x1000, DR_STR(g_netRoundSlaveTimeoutMessage, "NET TIMEOUT: SLAVE NEW"));
            Igievnt_NotifyNetworkEvent(&event);
        }
        // Retail deliberately invokes the handler twice on the slave path.
        Igievnt_NotifyNetworkEvent(&event);
    }
}
}

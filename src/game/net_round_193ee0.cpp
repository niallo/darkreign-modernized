// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x193ee0..0x1941e8 (776 bytes).
// Clean-room ordinary C++ reconstruction of Net_round.c drop-nodes routine.
// Compiled with profile vc42-omit-frame-pointer (retail omits EBP frame and
// uses EBP as a general-purpose register, matching nearby Net TUs 0x18f940/0x18fd90).
// Names and array extents (8 observed DWORD slots) are provisional.
#include <string.h>

extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
extern const char source_path[];
extern const char text_2116a4[], text_211690[], text_211658[], text_211634[];
extern const char text_211624[], text_2115fc[], text_2115e4[], text_2115c8[];
extern const char text_2115b8[], text_2115a4[];
extern int g_netRoundTimedOut[8], peer_ack_314a08[8];
extern unsigned int peer_round_3148b8[8], rounds;

void __cdecl Game_Report(int, const char *, ...);
void __cdecl Debug_Log(const char *, ...);
int __fastcall NetSession_ConsoleIsHost();
void __fastcall Net_DisconnectAndShutdown();
int __fastcall NetSlot_IsPlayer(int);
int __fastcall NetSlot_GetConsoleSlot();
void __fastcall Net_BroadcastQuery();
void __fastcall Net_Pump();
// Callee RVA 0x1906e0 defines AX only; consumer forwards its low word.
unsigned short __fastcall NetSlot_ReadPlayerId(int);
void __fastcall NetSession_DestroyPlayer(unsigned short);
signed char __fastcall NetSlot_GetTeam(int);
void __fastcall Orders_EnqueueCommand60(int);
__declspec(dllimport) unsigned long __stdcall timeGetTime();

#define CONTEXT(n) (g_reportFile = source_path, g_reportLine = (n))
#define REPORT(n, t) CONTEXT(n); Game_Report(0x1000, t)

void __fastcall NetRound_DropNodes() {
    REPORT(428, text_2116a4);
    Debug_Log(text_211690);
    if (!NetSession_ConsoleIsHost()) {
        Net_DisconnectAndShutdown();
        return;
    }

    int i;
    int all = 1;
    for (i = 0; i < 8; ++i) {
        if (NetSlot_IsPlayer(i) &&
            NetSlot_GetConsoleSlot() != i &&
            !g_netRoundTimedOut[i]) {
            all = 0;
        }
    }
    if (all) {
        REPORT(462, text_211658);
        Net_DisconnectAndShutdown();
        return;
    }

    REPORT(474, text_211634);
    CONTEXT(475);
    Game_Report(0x1000, text_211624, rounds);
    memset(peer_ack_314a08, 0, sizeof(peer_ack_314a08));
    Net_BroadcastQuery();

    unsigned long start = timeGetTime();
    all = 0;
    while (timeGetTime() - start < 5000) {
        all = 1;
        for (i = 0; i < 8; ++i) {
            if (NetSlot_IsPlayer(i) &&
                !g_netRoundTimedOut[i] &&
                NetSlot_GetConsoleSlot() != i &&
                !peer_ack_314a08[i]) {
                all = 0;
            }
        }
        Net_Pump();
        if (all) {
            break;
        }
    }
    if (!all) {
        REPORT(507, text_2115fc);
        Net_DisconnectAndShutdown();
        return;
    }

    REPORT(512, text_2115e4);
    int desynced = 0;
    for (i = 0; i < 8; ++i) {
        if (NetSlot_IsPlayer(i) &&
            !g_netRoundTimedOut[i] &&
            NetSlot_GetConsoleSlot() != i &&
            rounds != peer_round_3148b8[i]) {
            desynced = 1;
            CONTEXT(528);
            Game_Report(0x1000, text_2115c8, i, peer_round_3148b8[i]);
        }
    }
    if (desynced) {
        REPORT(538, text_2115b8);
        Net_DisconnectAndShutdown();
        return;
    }

    for (i = 0; i < 8; ++i) {
        if (NetSlot_IsPlayer(i) && g_netRoundTimedOut[i]) {
            NetSession_DestroyPlayer(NetSlot_ReadPlayerId(i));
        }
    }
    for (i = 0; i < 8; ++i) {
        if (NetSlot_IsPlayer(i) &&
            NetSlot_GetConsoleSlot() != i &&
            g_netRoundTimedOut[i]) {
            Orders_EnqueueCommand60(NetSlot_GetTeam(i));
        }
    }
    REPORT(573, text_2115a4);
}
}

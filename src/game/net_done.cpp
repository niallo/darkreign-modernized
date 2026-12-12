// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18c9a0, 0x18ca93) (243 bytes).
// Queue symbol: @provisional_sub_18c9a0@0; semantic alias: @Net_Done@0 (ActivLink/Net.c).
// Shuts down the ActivLink networking subsystem, destroying the ANet dp_t context,
// flushing any remaining outgoing packets, and clearing the ignored-player list.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {
extern const char g_netPortAssertFile[];       // 0x20fc48: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c"
extern void *net_context_20f4f0;               // 0x20f4f0: ANet dp_t* context
extern int g_netActive;                        // 0x20f4f4: network initialized flag
extern void *g_netOutgoingQueueHead;           // 0x20fb1c: outgoing packet queue head
extern void *g_netOutgoingQueueTail;           // 0x20fb20: outgoing packet queue tail
extern char g_netIgnoreList[];                 // 0x312f98: ActivList of ignored players

extern const char g_netDoneEntryMsg[];         // 0x20fd08: "NET_done"
extern const char g_netDoneNotInitMsg[];       // 0x20fce4: "Shutting Down when not initialised"
extern const char g_netDoneQueueNotEmptyMsg[]; // 0x20fcb8: "Shutdown whilst items in the packet queue"
extern const char g_netDoneSuccessMsg[];       // 0x20fc94: "Network successfully de-initialized"

void __fastcall NetSession_Shutdown(void);     // 0x190960: Net_session.c ("NET_SESSION_done")
void __fastcall provisional_Net_round_c_routine_at_0x1938c0(void);           // 0x1938c0: Net_round.c round statistics shutdown
void __fastcall Net_EmptyPacketQueue(void);    // 0x18fe00: flush outgoing packet queue
void __fastcall ActivList_Clear(void *list);   // 0x195be0: clear ActivList
void __cdecl dpDestroy(void *dp, int flags);   // 0x19f7fc: anet2.dll!dpDestroy import thunk

int __fastcall Net_Done(void) {
    g_reportFile = g_netPortAssertFile;
    g_reportLine = 475;
    Game_Report(0x8000, DR_STR(g_netDoneEntryMsg, "NET_done"));

    if (!g_netActive) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 479;
        Game_Report(2, DR_STR(g_netDoneNotInitMsg, "Shutting Down when not initialised"));
        return 0;
    }

    NetSession_Shutdown();
    provisional_Net_round_c_routine_at_0x1938c0();

    dpDestroy(net_context_20f4f0, 0);
    net_context_20f4f0 = 0;

    if (g_netOutgoingQueueHead != 0 || g_netOutgoingQueueTail != 0) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 496;
        Game_Report(2, DR_STR(g_netDoneQueueNotEmptyMsg, "Shutdown whilst items in the packet queue"));
        Net_EmptyPacketQueue();
    }

    ActivList_Clear(g_netIgnoreList);
    g_netActive = 0;

    g_reportFile = g_netPortAssertFile;
    g_reportLine = 506;
    Game_Report(0x8000, DR_STR(g_netDoneSuccessMsg, "Network successfully de-initialized"));
    return 1;
}
}

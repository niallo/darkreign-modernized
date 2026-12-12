// GOG 2.1.0.46 DKREIGN.EXE RVA 0x18d1f0..0x18d278 (136 bytes), ActivLink\Net.c.
// Queue symbol: provisional_sub_18d1f0.
// Signals the background network thread stop event, yields via Sleep(0) until
// the thread clears g_netThreadActive, and if a network session is active with
// a valid ANet dp_t context, calls dpSetActiveThread to return ownership to the
// calling thread and checks the result via Net_CheckResult.

#include "retail_strings.h"

extern "C" {
__declspec(dllimport) int __stdcall SetEvent(void *eventHandle); // IAT RVA 0x36858c
__declspec(dllimport) void __stdcall Sleep(unsigned long ms);    // IAT RVA 0x368550

extern const char *g_reportFile;           // RVA 0x327608
extern int g_reportLine;                   // RVA 0x32772c
extern void *g_netThreadStopEvent;         // RVA 0x312fa8
extern volatile int g_netThreadActive;     // RVA 0x20fb10
extern void *net_context_20f4f0;           // RVA 0x20f4f0 (existing binding)

extern const char g_netPortAssertFile[];       // RVA 0x20fc48 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c")
extern const char g_netStopThreadReportMsg[];  // RVA 0x20ff68 ("Here boys")
extern const char g_netSetActiveThreadOpName[]; // RVA 0x20ff54 ("dpSetActiveThread")

unsigned char __cdecl Game_Report(int category, const char *format, ...);                     // RVA 0x61c90
int __fastcall NetSession_IsActive(void);                                                     // RVA 0x18d400
int __cdecl dpSetActiveThread(void *context);                                                 // RVA 0x19f814 (anet2!_daoot thunk)
int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line); // RVA 0x18fd90
}

extern "C" void __fastcall Net_StopThread(void)
{
    g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
    g_reportLine = 772;
    Game_Report(0x1000, DR_STR(g_netStopThreadReportMsg, "Here boys"));
    SetEvent(g_netThreadStopEvent);
    while (g_netThreadActive) {
        Sleep(0);
    }
    if (NetSession_IsActive() && net_context_20f4f0) {
        int result = dpSetActiveThread(net_context_20f4f0);
        Net_CheckResult(result,
                        DR_STR(g_netSetActiveThreadOpName, "dpSetActiveThread"),
                        DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c"),
                        781);
    }
}

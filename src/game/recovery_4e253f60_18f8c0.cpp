// GOG 2.1.0.46 DKREIGN.EXE RVA [0x18f8c0, 0x18f93d) (125 bytes), ActivLink\Net.c.
// Binding symbol: _Net_ThreadProc@4 (lpStartAddress passed to CreateThread at 0x18d1d2).
// Claims active ANet thread ownership via dpSetActiveThread, pumps network traffic
// every 100 ms while the stop event remains unsignaled (WAIT_TIMEOUT == 0x102),
// logs shutdown, clears g_netThreadActive, and returns 1.

#include "retail_strings.h"

extern "C" {
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *handle, unsigned long milliseconds); // IAT RVA 0x368590

extern void *net_context_20f4f0;            // RVA 0x20f4f0 (existing binding; ANet dp_t* context)
extern void *g_netThreadStopEvent;          // RVA 0x312fa8
extern volatile int g_netThreadActive;      // RVA 0x20fb10
extern const char *g_reportFile;            // RVA 0x327608
extern int g_reportLine;                    // RVA 0x32772c

extern const char g_netPortAssertFile[];       // RVA 0x20fc48 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c")
extern const char g_netSetActiveThreadOpName[]; // RVA 0x20ff54 ("dpSetActiveThread")
extern const char g_netHoundsCagedMessage[];   // RVA 0x2108e0 ("Hounds have been caged...")

int __cdecl dpSetActiveThread(void *context);                                                   // RVA 0x19f814
int __fastcall Net_CheckResult(int result, const char *operation, const char *file, int line);  // RVA 0x18fd90
void __fastcall Net_Pump(void);                                                                 // RVA 0x18caa0
unsigned char __cdecl Game_Report(int category, const char *format, ...);                       // RVA 0x61c90

unsigned long __stdcall Net_ThreadProc(void *param)
{
    int result;
    (void)param;

    result = dpSetActiveThread(net_context_20f4f0);
    Net_CheckResult(result,
                    DR_STR(g_netSetActiveThreadOpName, "dpSetActiveThread"),
                    DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c"),
                    2287);

    while (WaitForSingleObject(g_netThreadStopEvent, 100) == 0x102) {
        Net_Pump();
    }

    g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
    g_reportLine = 2296;
    Game_Report(0x1000, DR_STR(g_netHoundsCagedMessage, "Hounds have been caged..."));

    g_netThreadActive = 0;
    return 1;
}
}

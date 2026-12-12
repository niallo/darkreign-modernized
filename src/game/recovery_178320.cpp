#include "retail_strings.h"

extern "C" {

typedef void *HANDLE;

__declspec(dllimport) HANDLE __stdcall CreateEventA(
    void *securityAttrs,
    int manualReset,
    int initialState,
    const char *name);
__declspec(dllimport) unsigned long __stdcall GetLastError(void);
int __cdecl atexit(void (__cdecl *func)(void));

HANDLE g_shellWaitThreadStopEvent = {};               /* RVA 0x30fbb8 */
extern int g_shellWaitThreadStopEventCreated;           /* RVA 0x30fbbc */
extern char g_shellMouseSyncEventName[];                /* RVA 0x20bfb0 */
extern void __cdecl ShellWait_CloseStopEventOnce(void); /* RVA 0x178360 */

/*
 * Retail RVA 0x178320 (58 bytes), queue symbol provisional_sub_178320.
 * Static initializer for the MM_MOUSE SYNC wait-cursor stop event.
 */
void __cdecl Shell_InitWaitThreadStopEvent(void) {
    g_shellWaitThreadStopEvent = CreateEventA(
        0, 0, 0, DR_STR(g_shellMouseSyncEventName, "MM_MOUSE SYNC"));
    g_shellWaitThreadStopEventCreated = (GetLastError() != 0xB7);
    atexit(ShellWait_CloseStopEventOnce);
}

} /* extern "C" */

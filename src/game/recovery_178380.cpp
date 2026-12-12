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

HANDLE g_shellWaitThreadHandle = {};                    /* RVA 0x30fbc0 */
extern int g_shellWaitThreadKilledEventCreated;           /* RVA 0x30fbc4 */
extern char g_shellMouseKilledEventName[];                /* RVA 0x20bfc0 */
extern void __cdecl ShellWait_CloseThreadHandleOnce(void); /* RVA 0x1783c0 */

/*
 * Retail RVA 0x178380 (58 bytes), queue symbol provisional_sub_178380.
 * Static initializer for the MM_MOUSE KILLED wait-cursor completion event.
 */
void __cdecl Shell_InitWaitThreadKilledEvent(void) {
    g_shellWaitThreadHandle = CreateEventA(
        0, 0, 0, DR_STR(g_shellMouseKilledEventName, "MM_MOUSE KILLED"));
    g_shellWaitThreadKilledEventCreated = (GetLastError() != 0xB7);
    atexit(ShellWait_CloseThreadHandleOnce);
}

} /* extern "C" */

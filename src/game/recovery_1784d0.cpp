extern "C" {

typedef void *HANDLE;

__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    HANDLE handle,
    unsigned long milliseconds);
__declspec(dllimport) int __stdcall SetEvent(HANDLE handle);

extern HANDLE g_shellWaitThreadStopEvent; /* RVA 0x30fbb8 */
extern HANDLE g_shellWaitThreadHandle;    /* RVA 0x30fbc0 */

extern void __fastcall provisional_sub_672d0(void); /* RVA 0x672d0 */
extern void __fastcall BackBuffer_Present(void);    /* RVA 0x9cd80 */

/*
 * Retail RVA 0x1784d0 (68 bytes), existing binding _Shell_WaitCursorThreadProc@4.
 * Background thread procedure that animates and presents the wait cursor
 * until the stop event is signaled, then signals the killed event.
 */
unsigned long __stdcall Shell_WaitCursorThreadProc(void *param) {
    (void)param;
    while (WaitForSingleObject(g_shellWaitThreadStopEvent, 10) != 0) {
        provisional_sub_672d0();
        BackBuffer_Present();
    }
    SetEvent(g_shellWaitThreadHandle);
    return 1;
}

} /* extern "C" */

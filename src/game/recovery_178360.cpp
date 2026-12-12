/* GOG 2.1.0.46 DKREIGN.EXE RVA 0x178360..0x178380 (32 bytes).
 * Queue provenance: provisional_sub_178360. Semantic name is reconstructed.
 * One-shot cleanup closing g_shellWaitThreadStopEvent guarded by bit 0 of
 * g_shellWaitCleanupFlags (RVA 0x30fbc8).
 */

extern "C" {
extern void *g_shellWaitThreadStopEvent;
extern unsigned char g_shellWaitCleanupFlags; /* RVA 0x30fbc8 */
__declspec(dllimport) int __stdcall CloseHandle(void *handle);
}

extern "C" void __cdecl ShellWait_CloseStopEventOnce(void) {
    if (!(g_shellWaitCleanupFlags & 1)) {
        g_shellWaitCleanupFlags |= 1;
        CloseHandle(g_shellWaitThreadStopEvent);
    }
}

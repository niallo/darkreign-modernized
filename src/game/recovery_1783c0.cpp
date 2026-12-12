/* GOG 2.1.0.46 DKREIGN.EXE RVA 0x1783c0..0x1783e0 (32 bytes).
 * Queue provenance: provisional_sub_1783c0. Semantic name is reconstructed.
 * One-shot cleanup closing g_shellWaitThreadHandle guarded by bit 1 of
 * g_shellWaitCleanupFlags (RVA 0x30fbc8).
 */

extern "C" {
extern void *g_shellWaitThreadHandle;
extern unsigned char g_shellWaitCleanupFlags; /* RVA 0x30fbc8 */
__declspec(dllimport) int __stdcall CloseHandle(void *handle);
}

extern "C" void __cdecl ShellWait_CloseThreadHandleOnce(void) {
    if (!(g_shellWaitCleanupFlags & 2)) {
        g_shellWaitCleanupFlags |= 2;
        CloseHandle(g_shellWaitThreadHandle);
    }
}

// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18d3c0, 0x18d3de) (30 bytes).
// Queue symbol: provisional_sub_18d3c0.
// Polls the global network synchronization event handle (RVA 0x313e00) via
// WaitForSingleObject(handle, 0) (IAT 0x368590), returning 1 if signaled
// (WAIT_OBJECT_0 == 0) and 0 otherwise.

extern "C" {

typedef void *HANDLE;

HANDLE g_netEventHandle = {}; // RVA 0x313e00
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(HANDLE hHandle, unsigned long dwMilliseconds); // IAT RVA 0x368590

int __fastcall Net_IsEventSignaled(void) {
    if (WaitForSingleObject(g_netEventHandle, 0) != 0) {
        return 0;
    }
    return 1;
}

}

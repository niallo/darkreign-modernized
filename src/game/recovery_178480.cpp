// Retail RVA: 0x178480 (74 B), profile: vc42-squad
// Provisional queue symbol: provisional_sub_178480

extern "C" {
__declspec(dllimport) int __stdcall SetEvent(void* eventHandle);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
void __fastcall provisional_sub_67270(int cursorId);

extern void* g_shellWaitThread;
extern void* g_shellWaitThreadStopEvent;
extern void* g_shellWaitThreadHandle;

void __fastcall Shell_StopWaitThread() {
    if (g_shellWaitThread) {
        SetEvent(g_shellWaitThreadStopEvent);
        WaitForSingleObject(g_shellWaitThreadHandle, 0xFFFFFFFFUL);
        delete g_shellWaitThread;
        g_shellWaitThread = 0;
        provisional_sub_67270(0x35);
    }
}
}

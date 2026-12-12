// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x1783e0, 0x178478) (152 bytes total under vc42-cxx-eh):
//   - [0x1783e0, 0x178461): 129-byte function body (queue symbol provisional_sub_1783e0)
//   - [0x178461, 0x178478): 23-byte VC4.2 /GX EH handler and operator-delete unwind thunk
//   - [0x1bfae0, 0x1bfb08): 40-byte .xdata$x FuncInfo in .rdata
// Starts the shell wait-cursor animation thread when not already active:
// switches to cursor index 0x36 (54) and allocates a ShellWaitThread whose
// constructor launches Shell_WaitCursorThreadProc (RVA 0x1784d0) via CreateThread.

struct ShellWaitThread {
    unsigned long threadId;
    void *handle;

    ShellWaitThread(unsigned long (__stdcall *entry)(void *));
};

extern "C" {
ShellWaitThread *g_shellWaitThread = {}; // RVA 0x20bfac (.data)

__declspec(dllimport) void *__stdcall CreateThread(
    void *threadAttributes,
    unsigned long stackSize,
    unsigned long (__stdcall *startAddress)(void *),
    void *parameter,
    unsigned long creationFlags,
    unsigned long *threadId); // RVA 0x368594 (.idata KERNEL32!CreateThread)

unsigned long __stdcall Shell_WaitCursorThreadProc(void *parameter); // RVA 0x1784d0

int __fastcall provisional_sub_67270(int cursorIndex); // RVA 0x67270 (Cursor select)
}

inline ShellWaitThread::ShellWaitThread(unsigned long (__stdcall *entry)(void *)) {
    handle = CreateThread(0, 0, entry, 0, 0, &threadId);
}

extern "C" void __fastcall Shell_StartWaitCursor(void) {
    if (g_shellWaitThread == 0) {
        provisional_sub_67270(0x36);
        g_shellWaitThread = new ShellWaitThread(Shell_WaitCursorThreadProc);
    }
}

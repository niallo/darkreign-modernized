#include "game_error.h"
#include <stdlib.h>

typedef void (__cdecl *DebugShutdownFunction)();

struct DebugShutdownCallback {
    DebugShutdownCallback *next;
    DebugShutdownFunction run;
};

extern "C" {
DebugShutdownCallback *g_debugShutdownCallbacks = {};
extern const char g_debugAllocSourceFile[];
extern const char g_debugAllocError[];
}

static inline void allocateCallback(DebugShutdownCallback **result)
{
    DebugShutdownCallback *allocation = static_cast<DebugShutdownCallback *>(malloc(sizeof(DebugShutdownCallback)));
    if (!allocation) {
        g_errorFile = g_debugAllocSourceFile;
        g_errorLine = 91;
        // This diagnostic terminates before the caller can read the result.
        Game_Error(3, g_debugAllocError);
    } else {
        *result = allocation;
    }
}

extern "C" void __fastcall Debug_RegisterShutdownCallback(DebugShutdownFunction run, unsigned, unsigned)
{
    DebugShutdownCallback *node;
    allocateCallback(&node);
    if (!node) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_errorLine = 2609;
        Game_Error(3, "");
    }
    node->next = g_debugShutdownCallbacks;
    node->run = run;
    g_debugShutdownCallbacks = node;
}

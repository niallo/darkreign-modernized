// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x25090 (22 bytes)
// Existing binding: @Key_ClearState@0

#include <string.h>

extern "C" {
    extern unsigned char g_keyRawState[256];
    extern int g_keyHeldEvent;
}

extern "C" void __fastcall Key_ClearState(void) {
    memset(g_keyRawState, 0, sizeof(g_keyRawState));
    g_keyHeldEvent = 0;
}

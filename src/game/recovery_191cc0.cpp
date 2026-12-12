// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_session.c: NetSession_ClearReadyAndRefresh [0x191cc0, 0x191cf6) (54 B)
// Profile: vc42-squad

#include "retail_strings.h"

extern "C" {

extern int g_netSessionInfoReceived;            // RVA 0x313fa4 (.data)
extern char g_netSessionSourcePath[];           // RVA 0x210b6c ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c")
extern char g_netSessionConsoleHostAssertStr[]; // RVA 0x211050 ("NET_SESSION_console_host")

void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
void __fastcall NetSlot_SetFlagBit3(int slot, int ready);                     // RVA 0x1903e0
void __fastcall Net_BroadcastSlots(void);                                  // RVA 0x18ef20

void __fastcall NetSession_ClearReadyAndRefresh(void) {
    int slot;

    if (!g_netSessionInfoReceived) {
        DR_ASSERT_AT(1140, g_netSessionSourcePath, g_netSessionConsoleHostAssertStr, "NET_SESSION_console_host");
    }

    for (slot = 0; slot < 8; slot++) {
        NetSlot_SetFlagBit3(slot, 0);
    }

    Net_BroadcastSlots();
}

}

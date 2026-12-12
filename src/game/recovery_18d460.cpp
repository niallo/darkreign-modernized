// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18d460, 0x18d4b4) (84 bytes).
// Existing binding: @Net_SendMessageToSlot@12.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net.c (0x20fc48), line 942 (0x3ae).
// Logs "Sending Message to Slot %d", resolves slot -> playerId via NetSlot_GetPlayerId,
// returns 0 if invalid (0xfa01), otherwise forwards to Net_SendMessage.

#include "retail_strings.h"

extern "C" {

extern const char *g_reportFile;              // RVA 0x327608
extern int g_reportLine;                      // RVA 0x32772c
extern const char g_netPortAssertFile[];      // RVA 0x20fc48
extern const char g_netSendMessageToSlotFmt[];// RVA 0x20ffb8

void __cdecl Game_Report(int flags, const char *fmt, ...); // RVA 0x61c90
unsigned short __fastcall NetSlot_GetPlayerId(int slot);   // RVA 0x190220
int __fastcall Net_SendMessage(unsigned short playerId, const void *message, int length); // RVA 0x18d4c0

int __fastcall Net_SendMessageToSlot(int slot, const void *message, int length) {
    g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
    g_reportLine = 942;
    Game_Report(0x8000, DR_STR(g_netSendMessageToSlotFmt, "Sending Message to Slot %d"), slot);

    unsigned short playerId = NetSlot_GetPlayerId(slot);
    if (playerId == 0xfa01) {
        return 0;
    }
    return Net_SendMessage(playerId, message, length);
}

}

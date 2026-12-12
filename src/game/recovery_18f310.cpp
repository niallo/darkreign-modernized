// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x18f310, 0x18f37c) (108 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c" (RVA 0x20fc48),
// Game_Report line 1955 ("Could not send to id %d", RVA 0x210764).
// Queue symbol: @Net_BroadcastPacket@8.
// Compiler profile: vc42-omit-frame-pointer.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {

extern const char g_netPortAssertFile[];                                                     // RVA 0x20fc48
extern const char g_netBroadcastSendFailedFormat[];                                          // RVA 0x210764 (proposed)

unsigned short __fastcall NetSlot_GetPlayerId(int slot);                                     // RVA 0x190220
unsigned short __fastcall Net_GetLocalPlayerId(void);                                        // RVA 0x191d10
int __fastcall Net_SendPacket(unsigned short playerId, const void *data, unsigned int size); // RVA 0x18f170

int __fastcall Net_BroadcastPacket(const void *data, unsigned int size) {
    int slot;

    for (slot = 0; slot < 8; slot++) {
        unsigned short playerId = NetSlot_GetPlayerId(slot);
        if (playerId != 0xfa01 && playerId != Net_GetLocalPlayerId()) {
            if (!Net_SendPacket(playerId, data, size)) {
                g_reportFile = g_netPortAssertFile;
                g_reportLine = 1955;
                Game_Report(2,
                            DR_STR(g_netBroadcastSendFailedFormat, "Could not send to id %d"),
                            playerId);
            }
        }
    }

    return 1;
}

} // extern "C"

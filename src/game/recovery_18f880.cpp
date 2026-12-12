// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x18f880, 0x18f8bd) (61 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c" (RVA 0x20fc48),
// Game_Report line 2270 ("Received Info resp from invalid slot ???", RVA 0x2108b4).
// Queue symbol: @Net_HandleInfoResponse@8.
// Compiler profile: vc42-squad.

#include "game_report.h"
#include "retail_strings.h"

extern "C" {

extern const char g_netPortAssertFile[];                   // RVA 0x20fc48
extern const char g_netInfoRespInvalidSlotFormat[];        // RVA 0x2108b4 (proposed)

int __fastcall NetSlot_FindPlayerSlot(unsigned short playerId); // RVA 0x1901d0
void __fastcall NetPeer_RecordAck(int slot, unsigned int info); // RVA 0x194230 (proposed)

void __fastcall Net_HandleInfoResponse(unsigned short playerId, const unsigned int *info) {
    int slot = NetSlot_FindPlayerSlot(playerId);
    if (slot == -1) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 2270;
        Game_Report(1, DR_STR(g_netInfoRespInvalidSlotFormat, "Received Info resp from invalid slot ???"));
        return;
    }

    NetPeer_RecordAck(slot, *info);
}

} // extern "C"

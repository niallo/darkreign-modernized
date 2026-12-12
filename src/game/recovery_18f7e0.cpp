// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x18f7e0, 0x18f844) (100 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c" (RVA 0x20fc48),
// Game_Report line 2224 ("Received Disc resp from invalid slot ???", RVA 0x210888).
// Queue symbol: @Net_HandleCdResponse@8.
// Compiler profile: vc42-omit-frame-pointer.

#include "game_report.h"
#include "retail_strings.h"

struct NetSlotCdStatus {
    unsigned int words[3];
};

extern "C" {

extern const char g_netPortAssertFile[];                   // RVA 0x20fc48
extern const char g_netCdRespInvalidSlotFormat[];          // RVA 0x210888 (proposed)
extern NetSlotCdStatus g_netSlotCdStatus[8];               // RVA 0x313518
extern int g_netSlotCdStatusReceived[8];                   // RVA 0x3134d8

int __fastcall NetSlot_FindPlayerSlot(unsigned short playerId); // RVA 0x1901d0

void __fastcall Net_HandleCdResponse(unsigned short playerId, const NetSlotCdStatus *status) {
    int slot = NetSlot_FindPlayerSlot(playerId);
    if (slot == -1) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 2224;
        Game_Report(1, DR_STR(g_netCdRespInvalidSlotFormat, "Received Disc resp from invalid slot ???"));
        return;
    }

    g_netSlotCdStatus[slot] = *status;
    g_netSlotCdStatusReceived[slot] = 1;
}

} // extern "C"

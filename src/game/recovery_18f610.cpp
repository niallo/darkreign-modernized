// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x18f610, 0x18f667) (87 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source path evidence: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c" (RVA 0x20fc48),
// Game_Report line 2135 ("Received CRC resp from invalid slot ???", RVA 0x2107e0).
// Queue symbol: @Net_HandleCrcResponse@8.
// Compiler profile: vc42-squad.

#include "game_report.h"
#include "retail_strings.h"

struct NetSlotSyncRecord {
    unsigned int words[33];
};

extern "C" {

extern const char g_netPortAssertFile[];                   // RVA 0x20fc48
extern const char g_netCrcRespInvalidSlotFormat[];         // RVA 0x2107e0 (proposed)
extern NetSlotSyncRecord g_netSlotSyncRecords[8];          // RVA 0x3130b8
extern int g_netSlotSyncReceived[8];                       // RVA 0x3134f8

int __fastcall NetSlot_FindPlayerSlot(unsigned short playerId); // RVA 0x1901d0

void __fastcall Net_HandleCrcResponse(unsigned short playerId, const NetSlotSyncRecord *record) {
    int slot = NetSlot_FindPlayerSlot(playerId);
    if (slot == -1) {
        g_reportFile = g_netPortAssertFile;
        g_reportLine = 2135;
        Game_Report(1, DR_STR(g_netCrcRespInvalidSlotFormat, "Received CRC resp from invalid slot ???"));
        return;
    }

    g_netSlotSyncRecords[slot] = *record;
    g_netSlotSyncReceived[slot] = 1;
}

} // extern "C"

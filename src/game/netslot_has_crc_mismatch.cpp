// GOG 2.1.0.46 DKREIGN.EXE [0x18e430, 0x18e4fb) (203 bytes).
// Provisional inventory symbol: provisional_sub_18e430 (ActivLink\Net.c).
// Checks all active remote player slots for any 132-byte (0x84) CRC sync
// record mismatch against the local console slot. For each mismatching slot,
// logs "Dumping for node %d" and dumps its CRC record via NetSlot_ReportCrcRecord
// (0x18d6b0). Logs "CRC Detection : %d" with the all-match flag (1 = all match,
// 0 = mismatch detected) and returns 1 if any mismatch was detected, 0 otherwise.
// Direct caller: 0x13edf8 (immediately followed by NetSlot_HasCoreCrcMismatch at 0x13ee05).

#include <string.h>
#include "retail_strings.h"

namespace {
struct NetSlotSyncRecord {
    unsigned int words[33];
};
}

extern "C" {
int __fastcall NetSlot_IsPlayer(int slot);                           // 0x18ff00
int __fastcall NetSlot_GetConsoleSlot(void);                         // 0x190300
void __fastcall NetSlot_ReportCrcRecord(const NetSlotSyncRecord *);  // 0x18d6b0 (legacy claim: @provisional_Net_c_routine_at_0x18d6b0@4)
void __cdecl Game_Report(int category, const char *format, ...);     // 0x61c90

extern NetSlotSyncRecord g_netSlotSyncRecords[8]; // 0x3130b8
extern const char *g_reportFile;                  // 0x327608
extern int g_reportLine;                          // 0x32772c
extern char g_netPortAssertFile[];                // 0x20fc48 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c")
extern char g_netDumpNodeFmt[];                   // 0x2104e8 ("Dumping for node %d")
extern char g_netCrcDetectionFmt[];               // 0x2104d4 ("CRC Detection : %d")
}

extern "C" int __fastcall NetSlot_HasCrcMismatch(void) {
    int allMatch = 1;

    for (int slot = 0; slot < 8; ++slot) {
        if (NetSlot_IsPlayer(slot) &&
            NetSlot_GetConsoleSlot() != slot &&
            memcmp(&g_netSlotSyncRecords[NetSlot_GetConsoleSlot()],
                   &g_netSlotSyncRecords[slot],
                   sizeof(NetSlotSyncRecord)) != 0) {
            allMatch = 0;
            g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
            g_reportLine = 1235; // 0x4d3
            Game_Report(0x1000, DR_STR(g_netDumpNodeFmt, "Dumping for node %d"), slot);
            NetSlot_ReportCrcRecord(&g_netSlotSyncRecords[slot]);
        }
    }

    g_reportFile = DR_STR(g_netPortAssertFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c");
    g_reportLine = 1241; // 0x4d9
    Game_Report(0x1000, DR_STR(g_netCrcDetectionFmt, "CRC Detection : %d"), allMatch);

    return !allMatch;
}

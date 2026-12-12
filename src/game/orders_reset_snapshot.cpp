// LP64 override for src/orders_reset_snapshot.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0xa7100, 0xa7187) (135 bytes).
// Queue symbol: @sub_a7100@0 -> @Orders_ResetSnapshotState@0.
// Resets orders sync/snapshot state: sets g_ordersCurrentTick and
// g_ordersSnapshotTick to -1, zeroes g_ordersSnapshotActive, the 12-entry
// sync log ring buffer (head, tail, and 12 * 144-byte entries), and the
// 8-dword g_ordersSnapshotAckFlags array; removes "<workingDir>/listdump.log";
// and resets the backwards-formatting sync scratch cursor to the end of its
// static buffer.

#include "win32_shims/io.h"
#include <string.h>

#include "retail_strings.h"

struct OrdersSyncLogEntry {
    unsigned int header[4];
    char text[128];
};

extern "C" {
extern unsigned int g_ordersCurrentTick;          // RVA 0x30e1d0
extern unsigned int g_ordersSnapshotTick;         // RVA 0x30dae8
extern int g_ordersSnapshotActive;                 // RVA 0x30dae0
extern int g_ordersSyncLogHead;                    // RVA 0x30dae4
extern int g_ordersSyncLogTail;                    // RVA 0x30e1d4
extern OrdersSyncLogEntry g_ordersSyncLogEntries[12]; // RVA 0x30db10 (12 * 144 = 0x6c0 bytes)
extern unsigned int g_ordersSnapshotAckFlags[8];  // RVA 0x30daf0
extern char g_tacticsWorkingDirectory[];           // RVA 0x34d7ce
extern char g_ordersListDumpExt[];                 // RVA 0x1f68d4 (".log")
extern char g_ordersListDumpName[];                // RVA 0x1f68dc ("listdump")
extern char g_ordersListDumpSecondDir[];           // RVA 0x1f68e8 ("")
extern char g_ordersListDumpFirstDir[];            // RVA 0x1f68ec ("")
extern char g_ordersSyncFormatBuffer[1024];
extern char *g_ordersSyncFormatCursor;             // RVA 0x3182c8

void __fastcall Path_JoinParts(char *destination, const char *root,
                               const char *first, const char *second,
                               const char *name, const char *extension);
}

extern "C" void __fastcall Orders_ResetSnapshotState(void)
{
    char path[256];

    g_ordersCurrentTick = (unsigned int)-1;
    g_ordersSnapshotTick = (unsigned int)-1;
    g_ordersSnapshotActive = 0;
    g_ordersSyncLogHead = 0;
    g_ordersSyncLogTail = 0;
    memset(g_ordersSyncLogEntries, 0, sizeof(g_ordersSyncLogEntries));
    memset(g_ordersSnapshotAckFlags, 0, sizeof(g_ordersSnapshotAckFlags));

    Path_JoinParts(
        path,
        g_tacticsWorkingDirectory,
        DR_STR(g_ordersListDumpFirstDir, ""),
        DR_STR(g_ordersListDumpSecondDir, ""),
        DR_STR(g_ordersListDumpName, "listdump"),
        DR_STR(g_ordersListDumpExt, ".log")
    );
    _unlink(path);

    g_ordersSyncFormatCursor = g_ordersSyncFormatBuffer + sizeof(g_ordersSyncFormatBuffer) - 1;
}

// LP64 override for src/orders_dump_sync_strings.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0xa7330, 0xa73d6) (166 bytes).
// Queue symbol: @Orders_DumpSyncStrings@4.
// Dumps the orders sync string ring buffer (12 x 144-byte entries from
// g_ordersSyncLogTail to g_ordersSyncLogHead) along with the current
// sync CRC/tick header and trailing newline to the given FILE*.

#include <stdio.h>
#include <string.h>

#include "retail_strings.h"

struct OrdersSyncLogEntry {
    const char *file;
    int line;
    int cycle;
    unsigned int callerAddress;
    char text[128];
};

extern "C" {
extern unsigned int g_ordersCurrentTick;              // RVA 0x30e1d0
extern int g_ordersSyncLogHead;                        // RVA 0x30dae4
extern int g_ordersSyncLogTail;                        // RVA 0x30e1d4
extern OrdersSyncLogEntry g_ordersSyncLogEntries[12];  // RVA 0x30db10
extern char g_ordersSyncHeaderFormat[];                // RVA 0x1f68f0 ("\nSyncStr:  [CRC:%08X]\n\n")
extern char g_ordersSyncEntryFormat[];                 // RVA 0x1f6908 ("  %-25s%5d%8d : %s 0x%08X [%s]\n")
extern char g_ordersSyncTrailerFormat[];               // RVA 0x1f6928 ("\n")

const char *__fastcall Game_LookupModuleName(unsigned int address);
}

extern "C" void __fastcall Orders_DumpSyncStrings(FILE *stream)
{
    int index;

    fprintf(stream, DR_STR(g_ordersSyncHeaderFormat, "\nSyncStr:  [CRC:%08X]\n\n"), g_ordersCurrentTick);

    index = g_ordersSyncLogTail;
    while (g_ordersSyncLogHead != index) {
        OrdersSyncLogEntry *entry = &g_ordersSyncLogEntries[index];
        const char *fileName = strrchr(entry->file, '\\');
        const char *moduleName;

        fileName++;
        moduleName = Game_LookupModuleName(entry->callerAddress);

        fprintf(
            stream,
            DR_STR(g_ordersSyncEntryFormat, "  %-25s%5d%8d : %s 0x%08X [%s]\n"),
            fileName,
            entry->line,
            entry->cycle,
            entry->text,
            entry->callerAddress,
            moduleName
        );

        index++;
        if (index >= 12) {
            index = 0;
        }
    }

    fprintf(stream, DR_STR(g_ordersSyncTrailerFormat, "\n"));
}

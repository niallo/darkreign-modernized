// GOG 2.1.0.46 DKREIGN.EXE [0xa7190, 0xa7299) (265 bytes).
// Queue symbol: provisional_sub_a7190 -> _Sim_ChecksumUpdate.
// Appends a NULL-terminated variadic list of string tokens (separated by
// spaces, truncated to 127 characters) into the current OrdersSyncLogEntry
// ring-buffer slot, records the caller's source file/line and current
// simulation tick, updates the running sync CRC (g_ordersCurrentTick) over
// the 4-byte zeroed field + formatted text, advances the 12-entry ring
// buffer head/tail, and resets the backwards-formatting scratch cursor.

#include "dr_types.h"
#include <stdarg.h>
#include <string.h>

struct OrdersSyncLogEntry {
    const char *file;
    int line;
    int tick;
    dr_ulong32 syncWord;
    char text[128];
};

extern "C" {
extern int g_ordersSyncLogHead;                       // RVA 0x30dae4
OrdersSyncLogEntry g_ordersSyncLogEntries[12] = {}; // RVA 0x30db10
extern unsigned int g_ordersCurrentTick;             // RVA 0x30e1d0
extern int g_ordersSyncLogTail;                       // RVA 0x30e1d4
extern char g_ordersSyncFormatBuffer[1024];
extern int g_ordersSyncLogLine;                       // RVA 0x3182c0 (proposed binding)
extern const char *g_ordersSyncLogFile;               // RVA 0x3182c4 (proposed binding)
extern char *g_ordersSyncFormatCursor;                // RVA 0x3182c8

int __fastcall provisional_Shared_simulation_tick_getter_071b80(void);              // RVA 0x71b80
unsigned long __fastcall Crc_Update(unsigned long seed,
                                    const unsigned char *data,
                                    unsigned int count); // RVA 0x15550
}

extern "C" void __cdecl Sim_ChecksumUpdate(const char *firstToken, ...)
{
    OrdersSyncLogEntry *entry = &g_ordersSyncLogEntries[g_ordersSyncLogHead];
    va_list args;
    va_start(args, firstToken);

    int totalLen = 0;
    char *dst = entry->text;
    const char *token = firstToken;

    do {
        int len = strlen(token);
        if (len + totalLen > 126) {
            len = 126 - totalLen;
        }
        memcpy(dst, token, len);
        dst += len;
        *dst++ = ' ';
        totalLen += len + 1;
        token = va_arg(args, const char *);
    } while (token != 0 && totalLen < 127);

    *dst = '\0';

    entry->file = g_ordersSyncLogFile;
    entry->line = g_ordersSyncLogLine;
    entry->tick = provisional_Shared_simulation_tick_getter_071b80();
    entry->syncWord = 0;

    g_ordersCurrentTick = Crc_Update(
        g_ordersCurrentTick,
        reinterpret_cast<const unsigned char *>(&entry->syncWord),
        totalLen + 4
    );

    g_ordersSyncLogHead++;
    if (g_ordersSyncLogHead >= 12) {
        g_ordersSyncLogHead = 0;
    }
    if (g_ordersSyncLogHead == g_ordersSyncLogTail) {
        g_ordersSyncLogTail++;
        if (g_ordersSyncLogTail >= 12) {
            g_ordersSyncLogTail = 0;
        }
    }

    g_ordersSyncFormatCursor = g_ordersSyncFormatBuffer + sizeof(g_ordersSyncFormatBuffer) - 1;
}

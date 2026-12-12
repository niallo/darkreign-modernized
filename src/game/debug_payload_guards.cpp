// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0x272a0, 501 retail bytes.
// Independent reconstruction from decoded control flow. Layout view is provisional.
#include "debug_allocation_record.h"
#include "game_report.h"
struct ReportModule {
    const ReportModule *next;
    unsigned base;
    const char *name;
};
extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
extern const char *g_reportUnknownModule, *g_reportKernelModule;
extern int g_reportModuleListEnabled;
extern const ReportModule *g_reportModuleList;
extern char g_debugAllocationTraceFormat[];
void __fastcall Game_ReportStack();
}
static inline const char *lookupModule(unsigned address)
{
    if (address > 0x80000000u) return g_reportKernelModule;
    if (g_reportModuleListEnabled) {
        const ReportModule *entry = g_reportModuleList;
        while (entry) {
            if (entry->base <= address) return entry->name;
            entry = entry->next;
        }
    }
    return g_reportUnknownModule;
}
static inline void reportTrace(const unsigned *addresses)
{
    for (int i = 0; i < 15; ++i) {
        unsigned address = addresses[i];
        if (!address) break;
        const char *module = lookupModule(address);
        g_reportFile = 0;
        g_reportLine = 0;
        Game_Report(1, g_debugAllocationTraceFormat, address, module);
    }
}
extern "C" int __fastcall Debug_CheckTrackedPayloadGuards(
    const DebugAllocationRecord *record, const char *file, int line)
{
    const unsigned char *leading = record->bytes5c;
    // Unsigned arithmetic preserves the retail 32-bit address computation.
    const unsigned char *trailing = reinterpret_cast<const unsigned char *>(record)
        + 0x60u + static_cast<unsigned>(record->size54);
    int beginningIntact = 1, endIntact = 1;
    for (int i = 0; i < 4; ++i) {
        if (leading[i] != i) beginningIntact = 0;
        if (trailing[i] != i) endIntact = 0;
    }
    if (!beginningIntact) {
        g_reportFile = record->file10;
        g_reportLine = record->line14;
        Game_Report(1, "(Allocator) Beginning of memory block corrupted");
        reportTrace(record->trace18);
        g_reportFile = file;
        g_reportLine = line;
        Game_Report(1, "(Freeer)    Beginning of memory block corrupted");
        Game_ReportStack();
    }
    if (!endIntact) {
        g_reportFile = record->file10;
        g_reportLine = record->line14;
        Game_Report(1, "(Allocator) End of memory block corrupted");
        reportTrace(record->trace18);
        g_reportFile = file;
        g_reportLine = line;
        Game_Report(1, "(Freeer)    End of memory block corrupted");
        Game_ReportStack();
    }
    return beginningIntact && endIntact;
}

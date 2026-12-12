#include "dr_types.h"
#include <stdlib.h>
#include "game_error.h"
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x27c00, formerly provisional_sub_27c00.
// Mirrors AllocationTraceFrequency in src/debug_trace_frequency_report.cpp;
// integration should promote the common declaration to an owner header.
struct AllocationTrace {
    unsigned long addresses[15];
};
struct AllocationTraceFrequency {
    AllocationTraceFrequency *next;
    const char *file;
    int line;
    unsigned long count; // INC wraps modulo 2^32 in the pinned i386 profile.
    AllocationTrace trace;
};
DR_I386_SIZE_CHECK(TraceSizeCheck, sizeof(AllocationTrace) == 60);
DR_I386_SIZE_CHECK(RecordSizeCheck, sizeof(AllocationTraceFrequency) == 76);

extern "C" {
extern AllocationTraceFrequency *g_debugTraceFrequencies;
extern const char g_debugTraceFirstAllocationFile[];
extern const char g_debugTraceFirstAllocationError[];
extern const char g_debugTraceAppendAllocationFile[];
extern const char g_debugTraceAppendAllocationError[];
}

// ECX=file, EDX=line, by-value 60-byte trace on stack; RET 60.
// Return register contents are incidental: no consistent value on retail exits.
extern "C" void __fastcall Debug_RecordAllocationTraceFrequency(
    const char *file, int line, AllocationTrace trace)
{
    if (!g_debugTraceFrequencies) {
        AllocationTraceFrequency *record =
            (AllocationTraceFrequency *)malloc(sizeof(AllocationTraceFrequency));
        if (!record) {
            g_errorFile = DR_STR(g_debugTraceFirstAllocationFile,
                "D:\\Dev\\Projects\\DarkReign\\Debug.c");
            g_errorLine = 1769;
            Game_Error(3, DR_STR(g_debugTraceFirstAllocationError, ""));
        }
        // Retail continues here even if Game_Error returns after allocation fails.
        record->next = 0;
        record->file = file;
        record->line = line;
        record->count = 1;
        record->trace = trace;
        g_debugTraceFrequencies = record;
        return;
    }
    AllocationTraceFrequency *record = g_debugTraceFrequencies;
    while (record) {
        int equal = 0;
        if (record->file == file && record->line == line) {
            equal = 1;
            const unsigned long *incoming = trace.addresses;
            const unsigned long *recorded = record->trace.addresses;
            do {
                if (*recorded != *incoming)
                    equal = 0;
                ++incoming;
                ++recorded;
            } while (incoming < trace.addresses + 15);
        }
        if (equal) {
            ++record->count;
            return;
        }
        if (!record->next) {
            AllocationTraceFrequency *added =
                (AllocationTraceFrequency *)malloc(sizeof(AllocationTraceFrequency));
            if (!added) {
                g_errorFile = DR_STR(g_debugTraceAppendAllocationFile,
                    "D:\\Dev\\Projects\\DarkReign\\Debug.c");
                g_errorLine = 1809;
                Game_Error(3, DR_STR(g_debugTraceAppendAllocationError, ""));
            }
            added->next = 0;
            added->file = file;
            added->line = line;
            added->count = 1;
            added->trace = trace;
            record->next = added;
            return;
        }
        record = record->next;
    }
}

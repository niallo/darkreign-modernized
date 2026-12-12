#include <stdlib.h>

typedef struct DebugTraceFrequency {
    struct DebugTraceFrequency *next;
} DebugTraceFrequency;

#pragma data_seg(".data")
DebugTraceFrequency *g_debugTraceFrequencies = 0;
#pragma data_seg()

void __fastcall Debug_ResetTraceFrequencies(void)
{
    g_debugTraceFrequencies = 0;
}

void __fastcall Debug_FreeTraceFrequencies(void)
{
    DebugTraceFrequency *record = g_debugTraceFrequencies;
    while (record) {
        DebugTraceFrequency *next = record->next;
        free(record);
        record = next;
    }
}

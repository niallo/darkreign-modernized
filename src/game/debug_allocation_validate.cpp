#include "debug_allocation_record.h"

extern "C" {
extern DebugAllocationRecord *g_debugAllocationHead;
char g_debugUnknownAllocationSource[] = "FILEUNKN.OWN";

int __fastcall Debug_ValidateAllocationGuards(const DebugAllocationRecord *record, const char *file, int line);
int __fastcall Debug_CheckTrackedPayloadGuards(const DebugAllocationRecord *record, const char *file, int line);
}

extern "C" int __fastcall Debug_ValidateTrackedAllocations()
{
    const DebugAllocationRecord *record;
    int valid = 1;
    for (record = g_debugAllocationHead; record; record = record->link0c) {
        int intact;
        if (Debug_ValidateAllocationGuards(record, g_debugUnknownAllocationSource, 0))
            intact = Debug_CheckTrackedPayloadGuards(record, g_debugUnknownAllocationSource, 0) != 0;
        else
            intact = 0;
        if (!intact)
            valid = 0;
    }
    return valid;
}

extern "C" int __fastcall Debug_ValidateTrackedAllocation(const void *payload, const char *file, int line)
{
    const DebugAllocationRecord *record = reinterpret_cast<const DebugAllocationRecord *>(
        static_cast<const unsigned char *>(payload) - sizeof(DebugAllocationRecord));
    if (!Debug_ValidateAllocationGuards(record, file, line))
        return 0;
    return static_cast<unsigned>(Debug_CheckTrackedPayloadGuards(record, file, line)) >= 1u;
}

extern "C" int __fastcall Debug_ValidateTrackedAllocationsAt(const char *file, int line)
{
    const DebugAllocationRecord *record;
    int valid = 1;
    for (record = g_debugAllocationHead; record; record = record->link0c) {
        int intact;
        if (Debug_ValidateAllocationGuards(record, file, line))
            intact = static_cast<unsigned>(Debug_CheckTrackedPayloadGuards(record, file, line)) >= 1u;
        else
            intact = 0;
        if (!intact)
            valid = 0;
    }
    return valid;
}

// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x27840,0x2796e).
// Independent reconstruction; names/layouts are the repository's provisional views.
#include <stdlib.h>
#include <string.h>
#include "debug_allocation_record.h"
#include "debug_allocation_layout.h"
extern "C" {
extern const char *g_reportFile;
extern const char g_debugFreeNullFormat[];
extern int g_reportLine;
extern signed char g_debugAllocationLevel;
AllocationTreeNode *g_debugAllocationTree = {};
DebugAllocationRecord *g_debugAllocationHead = {};
extern int g_debugAllocationLiveCount, g_debugAllocationField14, g_debugAllocationField18;
void __cdecl Game_Report(int category, const char *format, ...);
void __fastcall Game_ReportStack();
int __fastcall Debug_ValidateAllocationGuards(const DebugAllocationRecord *, const char *, int);
int __fastcall Debug_CheckTrackedPayloadGuards(const DebugAllocationRecord *, const char *, int);
}
static inline AllocationTotals *findTotals(const AllocationTreeNode *node, const char *name)
{
    for (;;) {
        if (!node) return 0;
        int relation = _stricmp(name, node->name);
        if (relation < 0) node = node->left;
        else if (relation > 0) node = node->right;
        else return node->totals;
    }
}
extern "C" void __fastcall Debug_FreeTracked(void *payload, const char *file, int line)
{
    if (!payload) {
        g_reportFile = file;
        g_reportLine = line;
        Game_Report(1, g_debugFreeNullFormat);
        Game_ReportStack();
        return;
    }
    DebugAllocationRecord *record = reinterpret_cast<DebugAllocationRecord *>(
        static_cast<unsigned char *>(payload) - sizeof(DebugAllocationRecord));
    if (!Debug_ValidateAllocationGuards(record, file, line)) return;
    Debug_CheckTrackedPayloadGuards(record, file, line); // result deliberately ignored
    if (record->link0c) record->link0c->link08 = record->link08;
    if (record->link08) record->link08->link0c = record->link0c;
    else g_debugAllocationHead = record->link0c;
    g_debugAllocationField14 -= record->size54;
    g_debugAllocationField18 -= sizeof(DebugAllocationRecord) + 4;
    int size = record->size54;
    const char *name = record->file10;
    if (g_debugAllocationLevel >= 2) {
        AllocationTotals *totals = findTotals(g_debugAllocationTree, name);
        if (totals) {
            --totals->currentCount;
            totals->currentBytes -= size;
        }
    }
    record->field04 = 0;
    record->file10 = 0;
    for (int i = 0; i < 4; ++i) {
        record->bytes00[i] = 0x66;
        record->bytes58[i] = 0x66;
    }
    free(record);
    --g_debugAllocationLiveCount;
}

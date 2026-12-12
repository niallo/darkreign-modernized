#include <stdlib.h>
#include <string.h>

#include "debug_allocation_insert.h"
#include "game_error.h"

#include "debug_allocation_record.h"

extern "C" {
extern const char g_gameAssertFormat[];
extern char g_debugTotalsAllocationFile[];
extern char g_debugTotalsAllocationFormat[];
extern signed char g_debugAllocationLevel;
extern AllocationTreeNode *g_debugAllocationTree;
extern DebugAllocationRecord *g_debugAllocationHead;
extern int g_debugAllocationLiveCount;
extern int g_debugAllocationField10;
extern int g_debugAllocationField14;
extern int g_debugAllocationField18;
extern int g_debugAllocationField1c;
extern int g_debugAllocationField20;

void __fastcall Debug_CaptureAllocationTrace(unsigned *trace, int capacity);
}

static inline AllocationTotals *findAllocationFileTotals(const AllocationTreeNode *node, const char *name)
{
    for (;;) {
        if (!node)
            return 0;
        const int relation = _stricmp(name, node->name);
        if (relation < 0)
            node = node->left;
        else if (relation > 0)
            node = node->right;
        else
            return node->totals;
    }
}

extern "C" void *__fastcall Debug_AllocateTracked(int size, const char *, const char *file, int line)
{
    if (size <= 0) {
        g_errorFile = file;
        g_errorLine = line;
        Game_Error(4, g_gameAssertFormat, "size > 0");
    }

    DebugAllocationRecord *record = static_cast<DebugAllocationRecord *>(
        malloc(static_cast<unsigned>(size) + sizeof(DebugAllocationRecord) + 4));
    if (!record) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_errorLine = 1423;
        Game_Error(3, "");
    }

    ++g_debugAllocationLiveCount;
    int atBase = 0;
    const char *basename = file + strlen(file);
    do {
        if (basename == file) {
            atBase = 1;
        } else {
            const char ch = *--basename;
            if (ch == '\\' || ch == ':') {
                atBase = 1;
                ++basename;
            }
        }
    } while (!atBase);

    record->file10 = basename;
    record->field04 = 1;
    record->line14 = line;
    record->size54 = size;
    Debug_CaptureAllocationTrace(record->trace18, 15);

    record->link08 = 0;
    record->link0c = g_debugAllocationHead;
    g_debugAllocationHead = record;
    if (record->link0c)
        record->link0c->link08 = record;

    unsigned char *leading = record->bytes5c;
    unsigned char *tail = reinterpret_cast<unsigned char *>(record) + sizeof(DebugAllocationRecord) + record->size54;
    unsigned i;
    for (i = 0; i < 4; ++i) {
        record->bytes00[i] = static_cast<unsigned char>(i);
        record->bytes58[i] = static_cast<unsigned char>(i);
    }
    for (i = 0; i < 4; ++i) {
        leading[i] = static_cast<unsigned char>(i);
        tail[i] = static_cast<unsigned char>(i);
    }

    ++g_debugAllocationField10;
    g_debugAllocationField14 += size;
    g_debugAllocationField18 += sizeof(DebugAllocationRecord) + 4;
    if (g_debugAllocationField1c < g_debugAllocationField14)
        g_debugAllocationField1c = g_debugAllocationField14;
    if (g_debugAllocationField20 < g_debugAllocationField18)
        g_debugAllocationField20 = g_debugAllocationField18;

    const char *name = record->file10;
    if (g_debugAllocationLevel >= 2) {
        AllocationTotals *totals = findAllocationFileTotals(g_debugAllocationTree, name);
        if (!totals) {
            totals = static_cast<AllocationTotals *>(malloc(sizeof(AllocationTotals)));
            if (!totals) {
                g_errorFile = g_debugTotalsAllocationFile;
                g_errorLine = 1068;
                Game_Error(3, g_debugTotalsAllocationFormat);
            }
            totals->currentCount = 0;
            totals->currentBytes = 0;
            totals->firstCount = 0;
            totals->firstBytes = 0;
            totals->secondCount = 0;
            totals->secondBytes = 0;
            totals->opaque = 0;
            Debug_InsertAllocation(&g_debugAllocationTree, name, totals);
        }
        ++totals->currentCount;
        totals->currentBytes += size;
        if (static_cast<unsigned>(totals->firstCount) < static_cast<unsigned>(totals->currentCount))
            totals->firstCount = totals->currentCount;
        if (totals->firstBytes < totals->currentBytes)
            totals->firstBytes = totals->currentBytes;
        ++totals->secondCount;
        totals->secondBytes += size;
    }
    return record + 1;
}

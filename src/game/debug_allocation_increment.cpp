#include <string.h>
#include <stdlib.h>
#include "game_error.h"

#include "debug_allocation_insert.h"

static inline AllocationTotals *findMutableAllocationTotals(const AllocationTreeNode *node, const char *name)
{
    int (__cdecl *compare)(const char *, const char *) = _stricmp;
    for (;;) {
        if (!node)
            return 0;
        int relation = compare(name, node->name);
        if (relation < 0)
            node = node->left;
        else if (relation > 0)
            node = node->right;
        else
            return node->totals;
    }
}

extern "C" {
char g_debugTotalsAllocationFile[] = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
char g_debugTotalsAllocationFormat[] = "";

extern signed char g_debugAllocationLevel;
extern AllocationTreeNode *g_debugAllocationTree;

void __fastcall Debug_IncrementAllocation(const char *name, void *, unsigned bytes)
{
    if (g_debugAllocationLevel >= 2) {
        AllocationTotals *totals = findMutableAllocationTotals(g_debugAllocationTree, name);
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
        totals->currentBytes += bytes;
        if ((unsigned)totals->firstCount < (unsigned)totals->currentCount)
            totals->firstCount = totals->currentCount;
        if (totals->firstBytes < totals->currentBytes)
            totals->firstBytes = totals->currentBytes;
        ++totals->secondCount;
        totals->secondBytes += bytes;
    }
}
}

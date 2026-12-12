#include "game_report.h"
#include <string.h>

#include "debug_allocation_layout.h"

typedef void (__fastcall *AllocationRowCallback)(const char *name, const AllocationTotals *totals);

extern "C" const AllocationTotals *__fastcall Debug_FindAllocationTotals(const AllocationTreeNode *node, const char *name)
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

extern "C" void __fastcall Debug_WalkAllocationTree(const AllocationTreeNode *node, AllocationRowCallback callback)
{
    while (node) {
        Debug_WalkAllocationTree(node->left, callback);
        callback(node->name, node->totals);
        node = node->right;
    }
}

extern "C" void __fastcall Debug_ReportAllocationTotals(const char *name, const AllocationTotals *totals)
{
    g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
    g_reportLine = 1138;
    Game_Report(4, "%12s %6d %6dk %6d %6dk",
                name, totals->firstCount, (int)((totals->firstBytes + 512u) >> 10),
                totals->secondCount, (int)((totals->secondBytes + 512u) >> 10));
}

extern "C" void __fastcall Debug_ReportCurrentAllocations(const char *name, const AllocationTotals *totals)
{
    if (totals->currentCount) {
        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_reportLine = 1178;
        Game_Report(4, "%12s %6d %6dk",
                    name, totals->currentCount, (int)((totals->currentBytes + 512u) >> 10));
    }
}

static inline AllocationTotals *findDecrementTotals(const AllocationTreeNode *node, const char *name)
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
signed char g_debugAllocationLevel;
extern AllocationTreeNode *g_debugAllocationTree;

void __fastcall Debug_DecrementAllocation(const char *name, void *, unsigned bytes)
{
    if (g_debugAllocationLevel >= 2) {
        AllocationTotals *totals = findDecrementTotals(g_debugAllocationTree, name);
        if (totals) {
            --totals->currentCount;
            totals->currentBytes -= bytes;
        }
    }
}
}

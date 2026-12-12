#include "game_report.h"
#include "retail_strings.h"

#include "debug_allocation_layout.h"

#include <stdlib.h>

typedef void (__cdecl *DebugShutdownFunction)();
typedef void (__fastcall *AllocationRowCallback)(const char *name, const AllocationTotals *totals);

struct DebugShutdownCallback {
    DebugShutdownCallback *next;
    DebugShutdownFunction run;
};

struct ReportModule {
    ReportModule *next;
    unsigned long base;
    char *name;
};

extern "C" {
extern DebugShutdownCallback *g_debugShutdownCallbacks;
extern signed char g_debugAllocationLevel;
extern AllocationTreeNode *g_debugAllocationTree;
extern int g_reportModuleListEnabled;
extern ReportModule *g_reportModuleList;

extern const char g_debugTotalAllocHeaderFile[];
extern const char g_debugTotalAllocRuleFile[];
extern char g_debugTotalAllocHeader[];
extern char g_debugTotalAllocFmt[];
extern char g_debugTotalAllocRule[];

void __fastcall Debug_WalkAllocationTree(const AllocationTreeNode *node, AllocationRowCallback callback);
void __fastcall Debug_ReportAllocationTotals(const char *name, const AllocationTotals *totals);
}

/*
 * Debug.c shutdown routine at RVA 0x28450..0x28537 (231 bytes), lines 1148-1149.
 * Provisional queue symbol: @provisional_sub_28450@0.
 *
 * Runs and frees all registered shutdown callbacks on g_debugShutdownCallbacks,
 * then if g_debugAllocationLevel >= 2 reports the total allocation summary table
 * via Game_Report(4, ...) and walks g_debugAllocationTree in-order using
 * Debug_WalkAllocationTree and Debug_ReportAllocationTotals. Finally disables
 * g_reportModuleListEnabled and frees all entries (and their duplicated names)
 * in g_reportModuleList.
 *
 * Retail .data string provenance (GOG 2.1.0.46 DKREIGN.EXE):
 *   g_debugTotalAllocHeaderFile -> RVA 0x1d01bc (_path_1d01bc)
 *   g_debugTotalAllocHeader     -> RVA 0x1d01e0 (_text_1d01e0)
 *   g_debugTotalAllocFmt        -> RVA 0x1d020c (_format_1d020c)
 *   g_debugTotalAllocRuleFile   -> RVA 0x1d0210 (_path_1d0210)
 *   g_debugTotalAllocRule       -> RVA 0x1d0234 (_text_1d0234)
 */
extern "C" void __fastcall Debug_Shutdown()
{
    DebugShutdownCallback *callback = g_debugShutdownCallbacks;
    while (callback) {
        DebugShutdownCallback *current = callback;
        callback = callback->next;
        current->run();
        free(current);
    }
    g_debugShutdownCallbacks = 0;

    if (g_debugAllocationLevel >= 2) {
        g_reportFile = DR_STR(g_debugTotalAllocHeaderFile, "D:\\Dev\\Projects\\DarkReign\\Debug.c");
        g_reportLine = 1148;
        Game_Report(
            4,
            DR_STR(g_debugTotalAllocFmt, "%s"),
            DR_STR(g_debugTotalAllocHeader, "      Module SAlocs  SSize  TAlocs   TSize")
        );

        g_reportFile = DR_STR(g_debugTotalAllocRuleFile, "D:\\Dev\\Projects\\DarkReign\\Debug.c");
        g_reportLine = 1149;
        Game_Report(
            4,
            DR_STR(g_debugTotalAllocRule, "------------------------------------------")
        );

        const AllocationTreeNode *node = g_debugAllocationTree;
        while (node) {
            Debug_WalkAllocationTree(node->left, Debug_ReportAllocationTotals);
            Debug_ReportAllocationTotals(node->name, node->totals);
            node = node->right;
        }
    }

    g_reportModuleListEnabled = 0;
    ReportModule *module = g_reportModuleList;
    while (module) {
        ReportModule *next = module->next;
        free(module->name);
        free(module);
        module = next;
    }
}

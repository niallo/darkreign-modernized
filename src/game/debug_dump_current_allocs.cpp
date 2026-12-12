#include "game_report.h"
#include "retail_strings.h"

#include "debug_allocation_layout.h"

typedef void (__fastcall *AllocationRowCallback)(const char *name, const AllocationTotals *totals);

extern "C" {
extern signed char g_debugAllocationLevel;
extern AllocationTreeNode *g_debugAllocationTree;
extern const char g_debugCurrentAllocHeaderFile[];
extern const char g_debugCurrentAllocRuleFile[];
extern char g_debugCurrentAllocHeader[];
extern char g_debugCurrentAllocFmt[];
extern char g_debugCurrentAllocRule[];

void __fastcall Debug_WalkAllocationTree(const AllocationTreeNode *node, AllocationRowCallback callback);
void __fastcall Debug_ReportCurrentAllocations(const char *name, const AllocationTotals *totals);
}

/*
 * Debug.c routine at RVA 0x271d0..0x2724d (125 bytes), lines 1189-1190.
 * When g_debugAllocationLevel >= 2, reports the current-allocation table header
 * and separator rule via Game_Report(4, ...), then walks g_debugAllocationTree
 * in-order using Debug_WalkAllocationTree and Debug_ReportCurrentAllocations.
 *
 * Retail .data string provenance (GOG 2.1.0.46 DKREIGN.EXE):
 *   g_debugCurrentAllocHeaderFile -> RVA 0x1d0294 (retail_source_path_001d0294)
 *   g_debugCurrentAllocHeader     -> RVA 0x1d02b8 (_g_debugCurrentAllocHeader)
 *   g_debugCurrentAllocFmt        -> RVA 0x1d02d4 (_g_debugCurrentAllocFmt)
 *   g_debugCurrentAllocRuleFile   -> RVA 0x1d02d8 (retail_source_path_001d02d8)
 *   g_debugCurrentAllocRule       -> RVA 0x1d02fc (_g_debugCurrentAllocRule)
 */
extern "C" void __fastcall Debug_DumpCurrentAllocations()
{
    if (g_debugAllocationLevel >= 2) {
        g_reportFile = DR_STR(g_debugCurrentAllocHeaderFile, "D:\\Dev\\Projects\\DarkReign\\Debug.c");
        g_reportLine = 1189;
        Game_Report(
            4,
            DR_STR(g_debugCurrentAllocFmt, "%s"),
            DR_STR(g_debugCurrentAllocHeader, "      Module CAlocs  CSize")
        );

        g_reportFile = DR_STR(g_debugCurrentAllocRuleFile, "D:\\Dev\\Projects\\DarkReign\\Debug.c");
        g_reportLine = 1190;
        Game_Report(
            4,
            DR_STR(g_debugCurrentAllocRule, "--------------------------")
        );

        const AllocationTreeNode *node = g_debugAllocationTree;
        while (node) {
            Debug_WalkAllocationTree(node->left, Debug_ReportCurrentAllocations);
            Debug_ReportCurrentAllocations(node->name, node->totals);
            node = node->right;
        }
    }
}

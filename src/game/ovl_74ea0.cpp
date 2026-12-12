// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x74ea0, 0x74ecc) (44 bytes).
// Queue symbol: sub_74ea0; bound symbol: @Briefing_ForEachRule@4.
// Source unit: D:\Dev\Projects\DarkReign\briefing.c (adjacent to Briefing_CountRules at 0x74e80).
// Iterates the singly-linked briefing rule list headed at RVA 0x1e8100, passing
// each node's text (defaulting to the empty string at RVA 0x1e8150 when null)
// and id to the callback until the list ends or the callback returns 0.

#include "retail_strings.h"

struct BriefingRuleNode {
    const char *text;
    int id;
    BriefingRuleNode *next;
};

typedef int (__fastcall *BriefingRuleCallback)(const char *text, int id);

extern "C" {
BriefingRuleNode *g_briefingRuleListHead = {};   // RVA 0x1e8100 (_g_briefingRuleListHead)
extern const char g_briefingEmptyRuleText[];       // RVA 0x1e8150 (unbound "")
}

extern "C" void __fastcall Briefing_ForEachRule(BriefingRuleCallback callback) {
    BriefingRuleNode *node = g_briefingRuleListHead;
    while (node != 0) {
        const char *text = node->text;
        if (text == 0) {
            text = DR_STR(g_briefingEmptyRuleText, "");
        }
        if (!callback(text, node->id)) {
            break;
        }
        node = node->next;
    }
}

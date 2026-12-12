// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x74e80, 0x74e95) (21 bytes).
// Proposed semantic name; queue symbol sub_74e80.
// Retail source-path clues in adjacent routines [0x74cd0, 0x74e80) identify
// D:\Dev\Projects\DarkReign\briefing.c ("AddRule[%d] [%s]" at RVA 0x1e813c).
// Counts nodes in the singly-linked briefing rule list headed at RVA 0x1e8100.

struct BriefingRuleNode {
    char *text;
    int id;
    BriefingRuleNode *next;
};

extern "C" {
extern BriefingRuleNode *g_briefingRuleListHead; // RVA 0x1e8100 (unbound)
}

extern "C" int __fastcall Briefing_CountRules() {
    BriefingRuleNode *node = g_briefingRuleListHead;
    int count = 0;
    while (node != 0) {
        ++count;
        node = node->next;
    }
    return count;
}

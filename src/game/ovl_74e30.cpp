// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x74e30, 0x74e74) (68 bytes).
// Proposed semantic name: Briefing_ClearRules (@Briefing_ClearRules@0); queue symbol sub_74e30.
// Retail source-path clues in adjacent routines [0x74cd0, 0x74e80) identify
// D:\Dev\Projects\DarkReign\briefing.c ("AddRule[%d] [%s]" at RVA 0x1e813c).
// Frees every node (and its text buffer, if non-null) in the singly-linked
// briefing rule list headed at RVA 0x1e8100 and clears both head and tail
// pointers (RVAs 0x1e8100 and 0x1e8104).

struct BriefingRuleNode {
    char *text;
    int id;
    BriefingRuleNode *next;
};

extern "C" {
extern BriefingRuleNode *g_briefingRuleListHead; // RVA 0x1e8100 (_g_briefingRuleListHead)
extern BriefingRuleNode *g_briefingRuleListTail; // RVA 0x1e8104 (_g_briefingRuleListTail, proposed)
void __fastcall Game_FreeSlot(void *slot);       // RVA 0x262e0 (@Game_FreeSlot@4)
}

extern "C" void __fastcall Briefing_ClearRules() {
    BriefingRuleNode *next = g_briefingRuleListHead;
    while (next != 0) {
        BriefingRuleNode *node = next;
        next = next->next;
        if (node->text != 0) {
            Game_FreeSlot(&node->text);
        }
        Game_FreeSlot(&node);
    }
    g_briefingRuleListTail = 0;
    g_briefingRuleListHead = 0;
}

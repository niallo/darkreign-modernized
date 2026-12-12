// GOG 2.1.0.46 DKREIGN.EXE RVA [0x74cd0, 0x74d14) (68 bytes).
// Source unit: D:\Dev\Projects\DarkReign\briefing.c.
// Queue provenance: provisional_sub_74cd0.
// Semantic name: Briefing_ResetRules (original symbol name unresolved).
// Frees every node (and its text buffer, if non-null) in the singly-linked
// briefing rule list headed at RVA 0x1e8100 and clears both head and tail pointers.

struct BriefingRuleNode {
    char *text;
    int id;
    BriefingRuleNode *next;
};

extern "C" {
extern BriefingRuleNode *g_briefingRuleListHead; // RVA 0x1e8100 (_g_briefingRuleListHead)
BriefingRuleNode *g_briefingRuleListTail = {}; // RVA 0x1e8104 (_g_briefingRuleListTail)
void __fastcall Game_FreeSlot(void *slot);       // RVA 0x262e0 (@Game_FreeSlot@4)
}

extern "C" void __fastcall Briefing_ResetRules()
{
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

// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x74d20, 0x74e2c) (268 bytes).
// Semantic name: Briefing_AddRule (@Briefing_AddRule@8); queue symbol provisional_sub_74d20.
// Source file clue at RVA 0x1e8114: D:\Dev\Projects\DarkReign\briefing.c (line 425).
// Format string clue at RVA 0x1e813c: "AddRule[%d] [%s]".
// Allocates a BriefingRuleNode and a copy of the rule text, logs the rule via
// Game_Report, and inserts the node into the singly-linked briefing rule list
// (head at 0x1e8100, tail at 0x1e8104) in ascending order of signed rule id.

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

struct BriefingRuleNode {
    char *text;
    int id;
    BriefingRuleNode *next;
};

extern "C" {
extern BriefingRuleNode *g_briefingRuleListHead;   // RVA 0x1e8100 (_g_briefingRuleListHead)
extern BriefingRuleNode *g_briefingRuleListTail;   // RVA 0x1e8104 (_g_briefingRuleListTail)
extern const char g_briefingSourceFile[];          // RVA 0x1e8114 (proposed)
extern const char g_briefingAddRuleFmt[];          // RVA 0x1e813c (proposed)
void *__fastcall Game_Allocate(unsigned int size); // RVA 0x26220 (@Game_Allocate@4)
}

extern "C" void __fastcall Briefing_AddRule(const char *text, int id) {
    BriefingRuleNode *node;
    BriefingRuleNode *cur;
    BriefingRuleNode *prev;
    int textLen = strlen(text);
    g_reportFile = DR_STR(g_briefingSourceFile, "D:\\Dev\\Projects\\DarkReign\\briefing.c");
    g_reportLine = 425;
    Game_Report(8, DR_STR(g_briefingAddRuleFmt, "AddRule[%d] [%s]"), id, text);

    node = (BriefingRuleNode *)Game_Allocate(sizeof(BriefingRuleNode));
    node->text = (char *)Game_Allocate(textLen + 1);
    strcpy(node->text, text);
    node->next = 0;
    node->id = id;

    if (g_briefingRuleListHead != 0) {
        cur = g_briefingRuleListHead;
        prev = 0;
        while (cur != 0 && cur->id <= id) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == g_briefingRuleListHead || prev == 0) {
            node->next = g_briefingRuleListHead;
            g_briefingRuleListHead = node;
        } else if (cur == 0) {
            g_briefingRuleListTail->next = node;
            g_briefingRuleListTail = node;
        } else {
            node->next = prev->next;
            prev->next = node;
        }
    } else {
        g_briefingRuleListTail = node;
        g_briefingRuleListHead = node;
    }
}

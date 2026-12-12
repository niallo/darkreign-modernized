/*
 * Retail RVA 0x2a870 (size 33 bytes), queue symbol: @IgiDisp_AppendBriefingRuleLine@8.
 * Appends a wrapped rule line to the in-game briefing list box and returns 1.
 */

extern "C" {
extern int g_igiBriefingWrapWidth;
extern void *g_igiBriefingListBox;
void __fastcall Slist_AddItem(void *listBox, int index, const char *text, int param3, int param4, int wrapWidth);

int __fastcall IgiDisp_AppendBriefingRuleLine(const char *text, void *unused) {
    (void)unused;
    Slist_AddItem(g_igiBriefingListBox, -4, text, 0, 0, g_igiBriefingWrapWidth);
    return 1;
}
}

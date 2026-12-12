/*
 * Retail RVA 0x2a850 (size 28 bytes), queue symbol: @IgiDisp_AppendBriefingLine@4.
 * Appends a wrapped line of text to the in-game briefing list box.
 */

extern "C" {
extern int g_igiBriefingWrapWidth;
extern void *g_igiBriefingListBox;
void __fastcall Slist_AddItem(void *listBox, int index, const char *text, int param3, int param4, int wrapWidth);

void __fastcall IgiDisp_AppendBriefingLine(const char *text) {
    Slist_AddItem(g_igiBriefingListBox, -4, text, 0, 0, g_igiBriefingWrapWidth);
}
}

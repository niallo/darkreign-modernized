// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x2a690, 0x2a821) (401 bytes).
// Source unit: Igidisp.c (queue/binding symbol: @IgiDisp_OpenBriefingFile@8).
// Opens a mission briefing file (and multiplayer RULES section when a network
// session is active) into the zone 3 scrolling list box and captures input on
// zone 3.

#include "retail_strings.h"

struct Slist;

struct IgiZoneRecord {
    int id;
    int secondId;
    int type;
    unsigned short lx, ly, rx, ry, value;
    unsigned char flag16, flag17;
    unsigned long argument;
    void *nextactive;
    void *prevactive;
    union {
        Slist *listBox;
        #ifdef DR_PORT_LP64
        unsigned char raw[88];
#else
        unsigned char raw[80];
#endif
    } u;
};

typedef int (__fastcall *BriefingCharWidthCallback)(unsigned int ch);
typedef void (__fastcall *BriefingEmitLineCallback)(const char *line);
typedef int (__fastcall *BriefingRuleCallback)(const char *text, int id);

extern "C" {
// Bound/claimed globals:
extern IgiZoneRecord zones[98]; // RVA 0x343dac (_zones), stride 116 bytes; zones[3] = 0x343f08
extern int g_igiCapturedZone;   // RVA 0x343cf8 (_g_igiCapturedZone)
extern int g_singleByteText;    // RVA 0x32bfe0 (_g_singleByteText)

// Unbound globals (recorded in missing_bindings):
extern int g_igiBriefingWrapWidth;              // RVA 0x217d90 (.data BSS)
Slist *g_igiBriefingListBox = {};             // RVA 0x217d9c (.data BSS)
extern const char *g_igiNoBriefingText;         // RVA 0x343cb4 (.data BSS)
extern const char g_igiBriefingRulesSepBefore[]; // RVA 0x1d0bec (.data "")
extern const char g_igiBriefingRulesHeader[];    // RVA 0x1d0bf0 (.data "RULES")
extern const char g_igiBriefingRulesSepAfter[];  // RVA 0x1d0bf8 (.data "")

// Bound/claimed routines:
Slist * __fastcall ListBox_Create(int x0, int y0, int x1, int y1,
                                int style, int itemHeight,
                                void *drawCallback, void *cleanupCallback); // RVA 0x34c00 (@Slist_Create@32)
void __fastcall Slist_Destroy(Slist *listBox);                              // RVA 0x34cb0 (@Slist_Destroy@4)
void __fastcall Slist_Clear(Slist *listBox);                                // RVA 0x34f60 (@Slist_Clear@4)
int __fastcall Font_GetHeight(int fontIndex);                               // RVA 0x5abf0 (@Font_GetHeight@4)
void __fastcall IgiZone_SetStatus(int zoneId, int status);                  // RVA 0x66ad0 (@IgiZone_SetStatus@8)
int __fastcall Briefing_CountRules(void);                                   // RVA 0x74e80 (@Briefing_CountRules@0)
int __fastcall NetSession_IsActive(void);                                   // RVA 0x18d400 (@NetSession_IsActive@0)
void __fastcall Igidisp_DrawTextListItem(int a0, int a1, int a2, int a3,
                                         int a4, int a5, int a6, int a7);   // RVA 0x2a3c0 (@Igidisp_DrawTextListItem@32)

// Unbound or semantic-alias routines (recorded in missing_bindings):
unsigned char __fastcall provisional_Igizone_066b80(int zoneId); // RVA 0x66b80 (semantic alias for claimed @provisional_Igizone_066b80@4)
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              const char *secondary, int flags, int width); // RVA 0x34d30 (semantic alias for bound @list_add_34d30@24)
int __fastcall Briefing_LoadWrappedText(const char *filename,
                                        int sectionIndex,
                                        int maxWidth,
                                        BriefingCharWidthCallback charWidthCallback,
                                        BriefingEmitLineCallback emitLineCallback); // RVA 0x74c80
void __fastcall Briefing_ForEachRule(BriefingRuleCallback callback);                // RVA 0x74ea0
int __fastcall IgiDisp_GetSingleByteCharWidth(unsigned int ch);                     // RVA 0x2a830
int __fastcall IgiDisp_GetMultiByteCharWidth(unsigned int ch);                      // RVA 0x2a840
void __fastcall IgiDisp_AppendBriefingLine(const char *line);                       // RVA 0x2a850
int __fastcall IgiDisp_AppendBriefingRuleLine(const char *text, int id);            // RVA 0x2a870

void __fastcall IgiDisp_OpenBriefingFile(const char *filename, int sectionIndex)
{
    int left;
    int right;

    if (provisional_Igizone_066b80(3)) {
        Slist_Destroy(zones[3].u.listBox);
        zones[3].u.listBox = 0;
        IgiZone_SetStatus(3, 0);
        g_igiCapturedZone = 0;
    }

    left = zones[3].lx + 20;
    right = zones[3].rx - 20;
    g_igiBriefingWrapWidth = right - left;

    g_igiBriefingListBox = ListBox_Create(
        left,
        zones[3].ly + 25,
        right,
        zones[3].ry - 20,
        0,
        Font_GetHeight(0),
        (void *)Igidisp_DrawTextListItem,
        0);
    Slist_Clear(g_igiBriefingListBox);

    if (!Briefing_LoadWrappedText(
            filename,
            sectionIndex,
            g_igiBriefingWrapWidth,
            g_singleByteText ? IgiDisp_GetSingleByteCharWidth : IgiDisp_GetMultiByteCharWidth,
            IgiDisp_AppendBriefingLine)) {
        Slist_AddItem(g_igiBriefingListBox, -4, g_igiNoBriefingText, 0, 0, g_igiBriefingWrapWidth);
    }

    if (NetSession_IsActive()) {
        if (Briefing_CountRules() > 0) {
            Slist_AddItem(g_igiBriefingListBox, -4,
                          DR_STR(g_igiBriefingRulesSepBefore, ""),
                          0, 0, g_igiBriefingWrapWidth);
        }
        Slist_AddItem(g_igiBriefingListBox, -4,
                      DR_STR(g_igiBriefingRulesHeader, "RULES"),
                      0, 0, g_igiBriefingWrapWidth);
        Slist_AddItem(g_igiBriefingListBox, -4,
                      DR_STR(g_igiBriefingRulesSepAfter, ""),
                      0, 0, g_igiBriefingWrapWidth);
        Briefing_ForEachRule(IgiDisp_AppendBriefingRuleLine);
    }

    zones[3].u.listBox = g_igiBriefingListBox;
    IgiZone_SetStatus(3, 1);
    g_igiCapturedZone = 3;
}
}

#include "dr_types.h"
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x2cb50, 0x2d7b7) (3175 bytes).
// Queue/binding symbol: @Igidisp_DrawZone@4.
// Source unit evidence: Igidisp.c (in-game interface zone dispatcher).
// Compiler profile: vc42-squad.

#include <stddef.h>
#include <stdio.h>
#include "graph_blit.h"
#include "retail_strings.h"
#include "team_data_full.h"

struct IgiZoneChatPayload {
    unsigned short textX;
    unsigned short textY;
    unsigned short reserved28;
    unsigned char editing;
    unsigned char pad2b;
    unsigned char editBox[0x38];
    const unsigned char *text;
    unsigned char reserved68[8];
    int fontIndex;
};

struct IgiZoneProgressPayload {
    unsigned char reserved24[12];
    unsigned short barWidth;
};

// Scope-local view of the 116-byte Zone record (matching include/igizone.h through +0x24).
struct IgiZoneRecord {
    int id;
    int state;
    int type;
    unsigned short lx;
    unsigned short ly;
    unsigned short rx;
    unsigned short ry;
    unsigned short value;
    unsigned char dirty;
    unsigned char visible;
    unsigned long argument;
    IgiZoneRecord *nextActive;
    IgiZoneRecord *prevActive;
    union {
        IgiZoneChatPayload chat;
        IgiZoneProgressPayload progress;
        void *listBox;
        int fundsValue;
        unsigned char raw[80];
    } payload;
};

struct IgiTrailModeButtonLayout {
    unsigned char x;
    unsigned char width;
};

DR_I386_SIZE_CHECK(IgiZoneSizeCheck, sizeof(IgiZoneRecord) == 116);
DR_I386_SIZE_CHECK(IgiZoneDirtyCheck, offsetof(IgiZoneRecord, dirty) == 0x16);
DR_I386_SIZE_CHECK(IgiZonePayloadCheck, offsetof(IgiZoneRecord, payload) == 0x24);
DR_I386_SIZE_CHECK(IgiZoneChatEditingCheck, offsetof(IgiZoneRecord, payload.chat.editing) == 0x2a);
DR_I386_SIZE_CHECK(IgiZoneChatEditBoxCheck, offsetof(IgiZoneRecord, payload.chat.editBox) == 0x2c);
DR_I386_SIZE_CHECK(IgiZoneChatTextCheck, offsetof(IgiZoneRecord, payload.chat.text) == 0x64);
DR_I386_SIZE_CHECK(IgiZoneChatFontCheck, offsetof(IgiZoneRecord, payload.chat.fontIndex) == 0x70);
DR_I386_SIZE_CHECK(IgiZoneProgressWidthCheck, offsetof(IgiZoneRecord, payload.progress.barWidth) == 0x30);
DR_I386_SIZE_CHECK(IgiTrailLayoutSizeCheck, sizeof(IgiTrailModeButtonLayout) == 2);
DR_I386_SIZE_CHECK(IgiTeamDataSizeCheck, sizeof(TeamData) == 0x274);

extern "C" {
/* Bound globals (config/bindings.json) */
extern int g_singleByteText;                         // RVA 0x32bfe0
extern GraphBitmap g_igiInterfaceBitmaps[29];        // RVA 0x33f4b0
extern int g_igiSelectionBehaviorA;                  // RVA 0x343d98
extern int g_igiSelectionBehaviorB;                  // RVA 0x343d9c
extern int g_igiSelectionBehaviorC;                  // RVA 0x343da0
extern IgiZoneRecord zones[98];                      // RVA 0x343dac
extern int g_igiMouseX;                              // RVA 0x346f58
extern int g_igiMouseY;                              // RVA 0x346f5c
extern int g_igiMouseButtons;                        // RVA 0x346f60
extern int g_igiActiveZone;                          // RVA 0x346f7c
extern void *g_igiBuildListBoxes[4];                 // RVA 0x34714c
extern void *g_igiTrailListBox;                      // RVA 0x34716c
extern int g_igiTrailMode;                           // RVA 0x347274
extern unsigned char g_igiTrailModeChoices[3];       // RVA 0x347290
extern void *g_igiSaveListBox;                       // RVA 0x3474fc
extern void *g_igiCommListBox;                       // RVA 0x347608
extern int g_viewTeam;                               // RVA 0x34d664
extern unsigned char g_paletteRemaps[];              // RVA 0x36a000

/* Proposed semantic bindings (unbound or legacy-hex-only in config/bindings.json) */
extern const char g_igiChatBoxTitleKey[];            // RVA 0x1d1278: "IGI_CHAT_BOX_TITLE"
extern const char g_igiChatBoxTitleFallback[];       // RVA 0x1d1264: "IGI_CHAT_BOX_TITLE"
extern const char g_igiFundsFormat[];                // RVA 0x1d125c: "%0.9d"
extern const IgiTrailModeButtonLayout g_igiTrailModeButtonLayout[3] = {
    {0, 24},
    {24, 23},
    {47, 24}
}; // RVA 0x1d08d0
extern const unsigned char *g_igiStatusBannerText;   // RVA 0x343c88
extern const unsigned char *g_igiMultiLineTitle;     // RVA 0x343ca4
extern const unsigned char *g_igiTwoLineBody;        // RVA 0x343ca8
extern const unsigned char *g_igiThreeLineBody1;     // RVA 0x343cac
extern const unsigned char *g_igiThreeLineBody2;     // RVA 0x343cb0
extern const unsigned char *g_igiPromptSubtitle;     // RVA 0x343cd0
extern unsigned char g_igiViewTeamByte;              // RVA 0x343d90 (legacy _igi_343d90)
extern int g_igiProgressBarFrame;                    // RVA 0x346fa8
extern int g_igiDisplayedFunds;                      // RVA 0x347080 (legacy _igi_347080)
extern int g_igiActiveBuildTab;                      // RVA 0x347144 (legacy _igi_347144)
extern char g_igiDialogPrimaryText[255];             // RVA 0x34760c (legacy _igi_34760c)
extern char g_igiDialogSecondaryText[256];           // RVA 0x34770b (legacy _igi_34770b)
extern char g_igiPromptPrimaryText[256];             // RVA 0x347810 (legacy _p_347810)

/* Bound/claimed callees */
unsigned char __fastcall Team_HasMutualRelationship(int firstTeam, int secondTeam, int flags); // RVA 0x1a80
void __fastcall IgiDisp_DrawSelectionMarker(int x, int y, int width, int height, int color);   // RVA 0x28ec0
void __fastcall Igidisp_DrawPowerGauge();                                                      // RVA 0x2b420
void __fastcall IgiDisp_DrawTeamMapMarkers();                                                  // RVA 0x2c060
const unsigned char *__fastcall Text_LookUp(const char *key, int reportMissing, const char *fallback); // RVA 0x40f60
void __fastcall Font_DrawDigits(int x, int y, const unsigned char *digits);                    // RVA 0x58d50
int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex);                     // RVA 0x5a6b0
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
                              int fontIndex, const unsigned char *remap,
                              const GraphClipRect *clip, GraphBitmap *dest);                   // RVA 0x5a900
int __fastcall Font_GetHeight(int fontIndex);                                                  // RVA 0x5abf0
void __fastcall EditBox_Draw(void *editBox);                                                   // RVA 0x712a0
void __fastcall Graph_FillBitmapRect(GraphBitmap *dest, const GraphClipRect *clip,
                                     GraphDirtyGrid *dirtyGrid, int x, int y,
                                     int width, int height, int color);                        // RVA 0x9d010
void __fastcall Graph_BlitOpaqueRemapped(GraphBitmap *dest, const GraphClipRect *clip,
                                         GraphDirtyGrid *dirtyGrid, int dstX, int dstY,
                                         const GraphBitmap *src, int srcX, int srcY,
                                         int width, int height, const unsigned char *remap);   // RVA 0x9ef80

/* Proposed semantic callee bindings (unbound in config/bindings.json) */
void __fastcall Igidisp_DrawPanelFrame(int left, int top, int right, int bottom, int style);   // RVA 0x29770
void __fastcall ListBox_Draw(void *listBox);                                                   // RVA 0x35300
}

extern "C" void __fastcall Igidisp_DrawZone(int zoneId)
{
    if (!zones[zoneId].dirty) {
        return;
    }

    switch (zoneId) {
    case 1:
        Igidisp_DrawPanelFrame(zones[zoneId].lx, zones[zoneId].ly,
                               zones[zoneId].rx, zones[zoneId].ry, 1);
        if (zones[zoneId].payload.chat.editing) {
            EditBox_Draw(zones[zoneId].payload.chat.editBox);
        } else {
            provisional_sub_5a900(zones[zoneId].payload.chat.textX,
                          zones[zoneId].payload.chat.textY,
                          zones[zoneId].payload.chat.text,
                          0,
                          zones[zoneId].payload.chat.fontIndex,
                          g_paletteRemaps,
                          0,
                          0);
        }
        if (!g_singleByteText) {
            provisional_sub_5a900(zones[zoneId].payload.chat.textX,
                          (int)zones[zoneId].payload.chat.textY - 32,
                          Text_LookUp(
                              DR_STR(g_igiChatBoxTitleKey, "IGI_CHAT_BOX_TITLE"),
                              1,
                              DR_STR(g_igiChatBoxTitleFallback, "IGI_CHAT_BOX_TITLE")),
                          0,
                          zones[zoneId].payload.chat.fontIndex,
                          g_paletteRemaps,
                          0,
                          0);
        }
        break;

    case 2: {
        const unsigned char *text = g_igiStatusBannerText;
        int textWidth = Font_MeasureText(text, 0);
        int textHeight = Font_GetHeight(0);
        Igidisp_DrawPanelFrame(164, 196, 284, 236, 1);
        provisional_sub_5a900(164 + (120 - textWidth) / 2,
                      196 + (40 - textHeight) / 2,
                      text,
                      0,
                      0,
                      g_paletteRemaps,
                      0,
                      0);
        break;
    }

    case 3:
        Igidisp_DrawPanelFrame(zones[zoneId].lx, zones[zoneId].ly,
                               zones[zoneId].rx, zones[zoneId].ry, 1);
        Graph_BlitTransparent(Graph_GetDrawBitmap(),
                              0,
                              0,
                              (int)zones[zoneId].rx - 24,
                              zones[zoneId].ly,
                              &g_igiInterfaceBitmaps[9],
                              0,
                              192,
                              24,
                              24);
        ListBox_Draw(zones[zoneId].payload.listBox);
        break;

    case 4:
        Igidisp_DrawPanelFrame(zones[zoneId].lx, zones[zoneId].ly,
                               zones[zoneId].rx, zones[zoneId].ry, 1);
        ListBox_Draw(zones[zoneId].payload.listBox);
        break;

    case 9:
        IgiDisp_DrawSelectionMarker(zones[zoneId].lx,
                                    zones[zoneId].ly,
                                    (int)zones[zoneId].rx - (int)zones[zoneId].lx + 1,
                                    (int)zones[zoneId].ry - (int)zones[zoneId].ly + 1,
                                    0);
        ListBox_Draw(g_igiSaveListBox);
        break;

    case 10:
    case 11:
    case 40:
    case 41: {
        unsigned short srcX = 0;
        if (zoneId == g_igiActiveZone) {
            srcX = (unsigned short)(((g_igiMouseButtons & 1) ? 2 : 1) * 22);
        }
        int bitmapIndex = (zoneId == 40 || zoneId == 10) ? 17 : 18;
        Graph_BlitBitmap(Graph_GetDrawBitmap(),
                         0,
                         0,
                         zones[zoneId].lx,
                         zones[zoneId].ly,
                         &g_igiInterfaceBitmaps[bitmapIndex],
                         srcX,
                         0,
                         22,
                         22);
        break;
    }

    case 12:
        Igidisp_DrawPanelFrame(zones[zoneId].lx, zones[zoneId].ly,
                               zones[zoneId].rx, zones[zoneId].ry, 2);
        break;

    case 14: {
        Igidisp_DrawPanelFrame(zones[zoneId].lx, zones[zoneId].ly,
                               zones[zoneId].rx, zones[zoneId].ry, 2);
        int y1 = (g_igiDialogSecondaryText[0] == '\0' ? 10 : 0) + (int)zones[zoneId].ly + 15;
        int centerX = (int)zones[zoneId].lx + ((int)zones[zoneId].rx - (int)zones[zoneId].lx + 1) / 2;
        int width1 = Font_MeasureText((const unsigned char *)g_igiDialogPrimaryText, 1);
        provisional_sub_5a900(centerX - width1 / 2,
                      y1,
                      (const unsigned char *)g_igiDialogPrimaryText,
                      0,
                      1,
                      g_paletteRemaps,
                      0,
                      0);
        int centerX2 = (int)zones[zoneId].lx + ((int)zones[zoneId].rx - (int)zones[zoneId].lx + 1) / 2;
        int width2 = Font_MeasureText((const unsigned char *)g_igiDialogSecondaryText, 1);
        provisional_sub_5a900(centerX2 - width2 / 2,
                      (int)zones[zoneId].ly + 32,
                      (const unsigned char *)g_igiDialogSecondaryText,
                      0,
                      1,
                      g_paletteRemaps,
                      0,
                      0);
        break;
    }

    case 17: {
        Igidisp_DrawPanelFrame(zones[zoneId].lx, zones[zoneId].ly,
                               zones[zoneId].rx, zones[zoneId].ry, 2);
        int centerX = (int)zones[zoneId].lx + ((int)zones[zoneId].rx - (int)zones[zoneId].lx + 1) / 2;
        int width1 = Font_MeasureText((const unsigned char *)g_igiPromptPrimaryText, 1);
        provisional_sub_5a900(centerX - width1 / 2,
                      (int)zones[zoneId].ly + 20,
                      (const unsigned char *)g_igiPromptPrimaryText,
                      0,
                      1,
                      g_paletteRemaps,
                      0,
                      0);
        int y2 = (g_igiPromptPrimaryText[0] == '\0' ? -13 : 0) + (int)zones[zoneId].ly + 45;
        int centerX2 = (int)zones[zoneId].lx + ((int)zones[zoneId].rx - (int)zones[zoneId].lx + 1) / 2;
        const unsigned char *subtitle = g_igiPromptSubtitle;
        provisional_sub_5a900(centerX2 - Font_MeasureText(subtitle, 1) / 2,
                      y2,
                      subtitle,
                      0,
                      1,
                      g_paletteRemaps,
                      0,
                      0);
        break;
    }

    case 18:
        IgiDisp_DrawSelectionMarker(zones[zoneId].lx,
                                    zones[zoneId].ly,
                                    (int)zones[zoneId].rx - (int)zones[zoneId].lx + 1,
                                    (int)zones[zoneId].ry - (int)zones[zoneId].ly + 1,
                                    0);
        ListBox_Draw(g_igiCommListBox);
        break;

    case 20:
        Igidisp_DrawPanelFrame(zones[zoneId].lx, zones[zoneId].ly,
                               zones[zoneId].rx, zones[zoneId].ry, 2);
        provisional_sub_5a900((int)zones[zoneId].lx + 15,
                      (int)zones[zoneId].ly + 8,
                      g_igiMultiLineTitle,
                      0,
                      1,
                      g_paletteRemaps + 2 * 256,
                      0,
                      0);
        provisional_sub_5a900((int)zones[zoneId].lx + 15,
                      (int)zones[zoneId].ly + Font_GetHeight(1) + 10,
                      g_igiTwoLineBody,
                      0,
                      1,
                      g_paletteRemaps + 2 * 256,
                      0,
                      0);
        break;

    case 22:
        Igidisp_DrawPanelFrame(zones[zoneId].lx, zones[zoneId].ly,
                               zones[zoneId].rx, zones[zoneId].ry, 2);
        provisional_sub_5a900((int)zones[zoneId].lx + 15,
                      (int)zones[zoneId].ly + 8,
                      g_igiMultiLineTitle,
                      0,
                      1,
                      g_paletteRemaps + 2 * 256,
                      0,
                      0);
        provisional_sub_5a900((int)zones[zoneId].lx + 15,
                      (int)zones[zoneId].ly + Font_GetHeight(1) + 10,
                      g_igiThreeLineBody1,
                      0,
                      1,
                      g_paletteRemaps + 2 * 256,
                      0,
                      0);
        provisional_sub_5a900((int)zones[zoneId].lx + 15,
                      (int)zones[zoneId].ly + Font_GetHeight(1) * 2 + 12,
                      g_igiThreeLineBody2,
                      0,
                      1,
                      g_paletteRemaps + 2 * 256,
                      0,
                      0);
        break;

    case 26: {
        char buffer[20];
        zones[26].payload.fundsValue = g_igiDisplayedFunds;
        Graph_BlitBitmap(Graph_GetDrawBitmap(),
                         0,
                         0,
                         zones[zoneId].lx,
                         0,
                         &g_igiInterfaceBitmaps[2],
                         6,
                         0,
                         141,
                         32);
        sprintf(buffer, DR_STR(g_igiFundsFormat, "%0.9d"), g_igiDisplayedFunds);
        char *cursor = buffer;
        while (*cursor == '0' && (cursor - buffer) < 8) {
            *cursor = ':';
            ++cursor;
        }
        if (g_singleByteText) {
            provisional_sub_5a900((int)zones[zoneId].lx + 25,
                          (int)zones[zoneId].ly + 6,
                          (const unsigned char *)buffer,
                          0,
                          2,
                          g_paletteRemaps,
                          0,
                          0);
        } else {
            Font_DrawDigits((int)zones[zoneId].lx + 25,
                            (int)zones[zoneId].ly + 6,
                            (const unsigned char *)buffer);
        }
        break;
    }

    case 36:
        IgiDisp_DrawTeamMapMarkers();
        break;

    case 38: {
        int hoveredTeam;
        if (g_igiActiveZone == 38) {
            hoveredTeam = ((g_igiMouseY - (int)zones[38].ly) / 17) * 4 +
                          (g_igiMouseX - (int)zones[38].lx) / 13;
        } else {
            hoveredTeam = -1;
        }
        for (int team = 0; team < 8; ++team) {
            int state;
            if ((int)g_igiViewTeamByte == team) {
                state = 3;
            } else if (team == hoveredTeam) {
                state = (g_igiMouseButtons & 1) ? 3 : 2;
            } else if (team == g_viewTeam ||
                       g_teamData[g_viewTeam].values68[team] != 0 ||
                       Team_HasMutualRelationship(team, g_viewTeam, 4)) {
                state = 1;
            } else {
                state = 0;
            }
            int row = team / 4;
            int col = team % 4;
            int cellY = row * 17;
            Graph_BlitOpaqueRemapped(Graph_GetDrawBitmap(),
                                     0,
                                     0,
                                     (int)zones[zoneId].lx + col * 13,
                                     (int)zones[zoneId].ly + cellY,
                                     &g_igiInterfaceBitmaps[6],
                                     (col + state * 4) * 13,
                                     cellY,
                                     13,
                                     17,
                                     g_paletteRemaps + (g_teamData[team].palette << 8));
        }
        break;
    }

    case 39:
        Igidisp_DrawPowerGauge();
        break;

    case 44:
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 448, 64, 192, 250, 0);
        ListBox_Draw(g_igiBuildListBoxes[g_igiActiveBuildTab]);
        break;

    case 53:
    case 54:
    case 55: {
        int selectedIndex;
        switch (zoneId) {
        case 53:
            selectedIndex = (g_igiSelectionBehaviorC == 3) ? 3 : (2 - g_igiSelectionBehaviorC);
            break;
        case 54:
            selectedIndex = g_igiSelectionBehaviorB;
            break;
        case 55:
            selectedIndex = g_igiSelectionBehaviorA;
            break;
        }
        for (int i = 0; i < 3; ++i) {
            int offsetX = i * 30;
            int srcX = offsetX;
            if (selectedIndex != 3 && selectedIndex == i) {
                srcX = offsetX + 180;
            } else if (zoneId == g_igiActiveZone &&
                       (g_igiMouseX - (int)zones[zoneId].lx) / 30 == i) {
                srcX = offsetX + ((g_igiMouseButtons & 1) ? 180 : 90);
            }
            Graph_BlitBitmap(Graph_GetDrawBitmap(),
                             0,
                             0,
                             (int)zones[zoneId].lx + offsetX,
                             zones[zoneId].ly,
                             &g_igiInterfaceBitmaps[25],
                             srcX,
                             0,
                             30,
                             22);
        }
        break;
    }

    case 63: {
        for (unsigned short i = 0; i < 3; ++i) {
            unsigned short baseX = g_igiTrailModeButtonLayout[i].x;
            unsigned short srcX = baseX;
            if ((int)g_igiTrailModeChoices[i] == g_igiTrailMode) {
                srcX = (unsigned short)(baseX + 142);
            } else if (zoneId == g_igiActiveZone &&
                       (g_igiMouseX - (int)zones[zoneId].lx) / 23 == (int)i) {
                srcX = (unsigned short)(baseX + ((g_igiMouseButtons & 1) ? 2 : 1) * 71);
            }
            Graph_BlitBitmap(Graph_GetDrawBitmap(),
                             0,
                             0,
                             (int)zones[zoneId].lx + (int)baseX,
                             zones[zoneId].ly,
                             &g_igiInterfaceBitmaps[26],
                             srcX,
                             0,
                             g_igiTrailModeButtonLayout[i].width,
                             22);
        }
        break;
    }

    case 66:
        IgiDisp_DrawSelectionMarker(zones[zoneId].lx,
                                    zones[zoneId].ly,
                                    (int)zones[zoneId].rx - (int)zones[zoneId].lx + 1,
                                    (int)zones[zoneId].ry - (int)zones[zoneId].ly + 1,
                                    0);
        ListBox_Draw(g_igiTrailListBox);
        break;

    case 80:
    case 81:
    case 82:
    case 83: {
        int frame = 0;
        if (zoneId == 82) {
            frame = g_igiProgressBarFrame;
        }
        IgiDisp_DrawSelectionMarker((int)zones[zoneId].lx - 1,
                                    (int)zones[zoneId].ly - 1,
                                    (int)zones[zoneId].rx - (int)zones[zoneId].lx + 3,
                                    (int)zones[zoneId].ry - (int)zones[zoneId].ly + 3,
                                    0);
        Graph_BlitBitmap(Graph_GetDrawBitmap(),
                         0,
                         0,
                         zones[zoneId].lx,
                         zones[zoneId].ly,
                         &g_igiInterfaceBitmaps[27],
                         frame * 103,
                         0,
                         zones[zoneId].payload.progress.barWidth,
                         15);
        break;
    }

    default:
        break;
    }

    zones[zoneId].dirty = 0;
}

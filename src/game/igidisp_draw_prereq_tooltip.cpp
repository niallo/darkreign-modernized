// Target: GOG 2.1.0.46 DKREIGN.EXE [0x290c0, 0x294b9) (1017 bytes)
// Queue symbol: @IgiDisp_DrawPrereqTooltip@20
// Module: Igidisp (adjacent to IgiDisp_DrawFramedText at 0x29060 and
//         IgiDisp_DrawZoneTooltip at 0x29600; called from tooltip display
//         handlers at 0x2da68, 0x2dd7e, and 0x2df5f).

#include "graph_draw.h"

extern "C" {
extern char g_igiPrereqNameBuffers[30][64]; // .data RVA 0x217610 (missing binding)
extern int g_viewTeam;                   // .data RVA 0x34d664 (_g_igiViewTeam)
extern unsigned char g_paletteRemaps[];     // SLIB_DAT RVA 0x36a000 (_g_paletteRemaps)
extern unsigned char g_igiModePanelDirty;   // .data RVA 0x346f90 (_g_igiModePanelDirty)
extern unsigned char g_igiBackdropDirty;    // .data RVA 0x346f91 (_g_igiBackdropDirty)

void __fastcall Prereq_GetMissingNames(
    int prereqId,
    int team,
    char **outNames,
    int *outDirectCount,
    int *outIndirectCount);
int __fastcall Font_MeasureText(const char *text, int fontIndex);
int __fastcall Font_GetHeight(int fontIndex);
void __fastcall provisional_sub_5a900(
    int x,
    int y,
    const char *text,
    int limit,
    int fontIndex,
    const unsigned char *remap,
    const GraphClipRect *clip,
    GraphBitmap *dest);
void __fastcall Graph_FillBitmapRect(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *dirty,
    int x,
    int y,
    int width,
    int height,
    int color);
void __fastcall Graph_DrawLine(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *dirty,
    int x1,
    int y1,
    int x2,
    int y2,
    int color);
void __fastcall IgiZone_MarkAllActiveDirty();
}

extern "C" void __fastcall IgiDisp_DrawPrereqTooltip(
    int anchorX,
    int anchorY,
    int pointerX,
    const char *title,
    int prereqId
) {
    char *names[30];
    int directCount;
    int indirectCount;
    int i;
    int idx;
    int prereqBoxW;
    int prereqBoxH;
    int titleW;
    int titleH;
    int titleX;
    int titleY;
    int titleRight;
    int titleBottom;

    for (i = 0; i < 30; i++) {
        names[i] = g_igiPrereqNameBuffers[i];
    }

    Prereq_GetMissingNames(prereqId, g_viewTeam, names, &directCount, &indirectCount);

    prereqBoxW = 0;
    prereqBoxH = 2;
    idx = 0;
    for (i = 0; i < directCount; i++) {
        if (names[idx] != 0) {
            if (Font_MeasureText(g_igiPrereqNameBuffers[idx], 1) > prereqBoxW) {
                prereqBoxW = Font_MeasureText(g_igiPrereqNameBuffers[idx], 1);
            }
            prereqBoxH += Font_GetHeight(1) + 2;
        }
        idx++;
    }
    for (i = 0; i < indirectCount; i++) {
        if (names[idx] != 0) {
            if (Font_MeasureText(g_igiPrereqNameBuffers[idx], 1) > prereqBoxW) {
                prereqBoxW = Font_MeasureText(g_igiPrereqNameBuffers[idx], 1);
            }
            prereqBoxH += Font_GetHeight(1) + 2;
        }
        idx++;
    }

    titleW = Font_MeasureText(title, 1) + 6;
    titleH = Font_GetHeight(1) + 4;
    titleX = anchorX - titleW;
    titleY = anchorY - titleH / 2;
    titleRight = anchorX - 1;
    titleBottom = titleY + titleH - 1;

    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, titleX, titleY, titleRight, titleY, 0x44);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, titleX, titleY, titleX, titleBottom, 0x44);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, titleRight, titleY, titleRight, titleBottom, 0x42);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, titleX, titleBottom, titleRight, titleBottom, 0x42);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, titleX + 1, titleY + 1, titleW - 2, titleH - 2, 0);
    provisional_sub_5a900(titleX + 3, titleY + 2, title, 0, 1, g_paletteRemaps + 0x300, 0, 0);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, anchorX, anchorY, pointerX, anchorY, 0x42);

    if (indirectCount != 0 || directCount != 0) {
        int prereqX;
        int prereqY;
        int prereqRight;
        int prereqBottom;
        int row;

        prereqBoxW += 6;
        prereqX = titleX - prereqBoxW - 11;
        prereqY = titleY;
        if (prereqY + prereqBoxH >= 474) {
            prereqY = 474 - prereqBoxH;
        }
        prereqRight = prereqX + prereqBoxW - 1;
        prereqBottom = prereqY + prereqBoxH - 1;

        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, prereqX, prereqY, prereqRight, prereqY, 0x44);
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, prereqX, prereqY, prereqX, prereqBottom, 0x44);
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, prereqRight, prereqY, prereqRight, prereqBottom, 0x42);
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, prereqX, prereqBottom, prereqRight, prereqBottom, 0x42);
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, prereqX + 1, prereqY + 1, prereqBoxW - 2, prereqBoxH - 2, 0);
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, titleX - 11, anchorY, titleX, anchorY, 0x42);

        row = 0;
        idx = 0;
        for (i = 0; i < directCount; i++) {
            if (names[idx] != 0) {
                provisional_sub_5a900(
                    prereqX + 3,
                    prereqY + row * (Font_GetHeight(1) + 2) + 2,
                    names[idx],
                    0,
                    1,
                    g_paletteRemaps + 0x100,
                    0,
                    0);
                row++;
            }
            idx++;
        }
        for (i = 0; i < indirectCount; i++) {
            if (names[idx] != 0) {
                provisional_sub_5a900(
                    prereqX + 3,
                    prereqY + row * (Font_GetHeight(1) + 2) + 2,
                    names[idx],
                    0,
                    1,
                    g_paletteRemaps + 0x100,
                    0,
                    0);
                row++;
            }
            idx++;
        }
    }

    IgiZone_MarkAllActiveDirty();
    g_igiModePanelDirty = 1;
    g_igiBackdropDirty = 1;
}

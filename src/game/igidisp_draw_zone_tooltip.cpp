// Target: GOG 2.1.0.46 DKREIGN.EXE [0x29600, 0x29765) (357 bytes)
// Provisional symbol: provisional_sub_29600 -> IgiDisp_DrawZoneTooltip
// Module: Igidisp (adjacent to IgiDisp_DrawBuildButton at 0x29e40; called from
//         zone tooltip switch at 0x2d7ee..0x2d866 with zone index and label text).

#include "graph_draw.h"

struct Zone {
    int id;
    int state;
    int type;
    unsigned short lx;
    unsigned short ly;
    unsigned short rx;
    unsigned short ry;
    unsigned short value;
    unsigned char dirty;
    unsigned char flag17;
    unsigned long argument;
    Zone *nextActive;
    Zone *prevActive;
#ifdef DR_PORT_LP64
    unsigned char unknown24[88];
#else
    unsigned char unknown24[80];
#endif
};

extern "C" {
extern Zone zones[98];
extern unsigned char g_paletteRemaps[];
extern unsigned char g_igiModePanelDirty;
extern unsigned char g_igiBackdropDirty;

int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex);
int __fastcall Font_GetHeight(int fontIndex);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text,
                                      int maxWidth, int fontIndex,
                                      unsigned char *paletteRemap, int flag1,
                                      int flag2);
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap,
                                     const GraphClipRect *clip,
                                     GraphDirtyGrid *dirty, int x, int y,
                                     int width, int height, int color);
void __fastcall Graph_DrawLine(GraphBitmap *bitmap, const GraphClipRect *clip,
                               GraphDirtyGrid *dirty, int x1, int y1, int x2,
                               int y2, int color);
void __fastcall IgiZone_MarkAllActiveDirty();
}

extern "C" void __fastcall IgiDisp_DrawZoneTooltip(int zoneIndex,
                                                   const unsigned char *text) {
    int boxX = zones[zoneIndex].lx +
               (zones[zoneIndex].rx - zones[zoneIndex].lx + 1) / 3;
    int boxY = zones[zoneIndex].ry + 20;
    int boxW = Font_MeasureText(text, 1) + 6;
    int boxH = Font_GetHeight(1) + 4;
    int boxRight = boxX + boxW - 1;
    int boxBottom = boxY + boxH - 1;

    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, boxX, boxY, boxRight, boxY,
                   0x44);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, boxX, boxY, boxX, boxBottom,
                   0x44);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, boxRight, boxY, boxRight,
                   boxBottom, 0x42);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, boxX, boxBottom, boxRight,
                   boxBottom, 0x42);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, boxX + 1, boxY + 1,
                         boxW - 2, boxH - 2, 0);
    provisional_sub_5a900(boxX + 3, boxY + 2, text, 0, 1,
                          g_paletteRemaps + 0x300, 0, 0);
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, boxX + 5, zones[zoneIndex].ry,
                   boxX + 5, boxY, 0x42);
    IgiZone_MarkAllActiveDirty();
    g_igiModePanelDirty = 1;
    g_igiBackdropDirty = 1;
}

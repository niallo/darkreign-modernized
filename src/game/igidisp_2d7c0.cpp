// Target: GOG 2.1.0.46 DKREIGN.EXE [0x2d7c0, 0x2e2c1) (2817 bytes)
// Provisional symbol: sub_2d7c0 -> IgiDisp_DrawActiveZoneTooltip
// Module: Igidisp.c (called from main HUD update loop at 0x31a84 when
//         tooltips are enabled and g_igiActiveZone != 0).

#include <stdio.h>
#include "building_full.h"
#include "graph_draw.h"
#include "retail_strings.h"
#include "unit_type.h"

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
// Existing bound globals (config/bindings.json)
extern Zone zones[98];                          // 0x343dac
extern Building *g_igiSelectedBuilding;                    // 0x343d84: currently selected building
extern void *g_igiHoveredEntry;                 // 0x346f80: hovered build-list entry
extern unsigned char g_igiHoverActive;          // 0x346f84
extern int g_igiHoverX;                         // 0x346f88
extern int g_igiHoverY;                         // 0x346f8c
extern unsigned char g_igiModePanelDirty;    // 0x346f90
extern unsigned char g_igiBackdropDirty;  // 0x346f91
extern int g_igiActiveBuildTab;                          // 0x347144: build panel tab mode
extern int g_viewTeam;                          // 0x34d664
extern unsigned char g_paletteRemaps[];         // 0x36a000

// Proposed unbound globals (pending config/bindings.json admission)
extern const char g_igiFmtNameCostUpgrade[];    // 0x1d129c: "%s %dc"
extern const char g_igiFmtNameCostBuilding[];   // 0x1d1294: "%s %dc"
extern const char g_igiFmtNameCostUnit[];       // 0x1d128c: "%s %dc"
extern char g_igiTooltipBuffer[];               // 0x217f98: formatted tooltip scratch buffer
extern const char *g_igiTooltipWaterFormat;     // 0x343c00: water button tooltip format string
extern const unsigned char *g_igiMainZoneTooltip0; // 0x343c34: zone 23 tooltip text
extern const unsigned char *g_igiMainZoneTooltip1; // 0x343c38: zone 24 tooltip text
extern const unsigned char *g_igiMainZoneTooltip2; // 0x343c3c: zone 25 tooltip text
extern const unsigned char *g_igiMainZoneTooltip3; // 0x343c40: zone 26 tooltip text
extern const unsigned char *g_igiMainZoneTooltip4; // 0x343c44: zone 27 tooltip text
extern const unsigned char *g_igiMainZoneTooltip5; // 0x343c48: zone 28 tooltip text
extern const unsigned char *g_igiMainZoneTooltip6; // 0x343c4c: zone 29 tooltip text
extern const unsigned char *g_igiTooltipNoUpgrade; // 0x343c50: no-upgrade available text
extern const unsigned char *g_igiTooltipUpgradeButton; // 0x343c54: default upgrade button text
extern int g_igiWaterTooltipAmount;             // 0x346f98: max water amount shown on zone 95

// Existing bound/claimed callees
void __fastcall IgiDisp_DrawZoneTooltip(int zoneIndex, const unsigned char *text);
int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text,
                              int maxWidth, int fontIndex,
                              unsigned char *paletteRemap, int flag1,
                              int flag2);
int __fastcall Font_GetHeight(int fontIndex);
void __fastcall IgiZone_MarkAllActiveDirty(void);
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap,
                                     const GraphClipRect *clip,
                                     GraphDirtyGrid *dirty, int x, int y,
                                     int width, int height, int color);
void __fastcall Graph_DrawLine(GraphBitmap *bitmap, const GraphClipRect *clip,
                               GraphDirtyGrid *dirty, int x1, int y1, int x2,
                               int y2, int color);
unsigned char __fastcall Prereq_CanBuild(unsigned short prereqId, int team);

// Proposed unbound callees (pending config/bindings.json admission)
void __fastcall IgiDisp_DrawPrereqTooltip(int anchorX, int anchorY,
                                          int pointerX, const char *title,
                                          unsigned short prereqId); // 0x290c0
int __fastcall Building_CanUpgrade(Building *building);             // 0xcb200
}

#define DRAW_LEFT_TOOLTIP(anchorXExpr, anchorYExpr, pointerXExpr, textExpr)     \
    do {                                                                        \
        int _anchorX = (anchorXExpr);                                           \
        int _anchorY = (anchorYExpr);                                           \
        int _pointerX = (pointerXExpr);                                         \
        const unsigned char *_text = (textExpr);                                \
        int _boxW = Font_MeasureText(_text, 1) + 6;                             \
        int _boxH = Font_GetHeight(1) + 4;                                      \
        int _boxLeft = _anchorX - _boxW;                                        \
        int _boxRight = _anchorX - 1;                                           \
        int _boxTop = _anchorY - _boxH / 2;                                     \
        int _boxBottom = _boxTop + _boxH - 1;                                   \
                                                                                \
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, _boxLeft, _boxTop,          \
                       _boxRight, _boxTop, 0x44);                               \
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, _boxLeft, _boxTop,          \
                       _boxLeft, _boxBottom, 0x44);                             \
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, _boxRight, _boxTop,         \
                       _boxRight, _boxBottom, 0x42);                            \
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, _boxLeft, _boxBottom,       \
                       _boxRight, _boxBottom, 0x42);                            \
        Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, _boxLeft + 1,         \
                             _boxTop + 1, _boxW - 2, _boxH - 2, 0);             \
        provisional_sub_5a900(_boxLeft + 3, _boxTop + 2, _text, 0, 1,                   \
                      g_paletteRemaps + 0x300, 0, 0);                           \
        Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, _anchorX, _anchorY,         \
                       _pointerX, _anchorY, 0x42);                              \
        IgiZone_MarkAllActiveDirty();                                           \
        g_igiModePanelDirty = 1;                                             \
        g_igiBackdropDirty = 1;                                           \
    } while (0)

extern "C" void __fastcall IgiDisp_DrawActiveZoneTooltip(int zoneIndex) {
    switch (zoneIndex) {
    case 23:
        IgiDisp_DrawZoneTooltip(zoneIndex, g_igiMainZoneTooltip0);
        break;
    case 24:
        IgiDisp_DrawZoneTooltip(zoneIndex, g_igiMainZoneTooltip1);
        break;
    case 25:
        IgiDisp_DrawZoneTooltip(zoneIndex, g_igiMainZoneTooltip2);
        break;
    case 26:
        IgiDisp_DrawZoneTooltip(zoneIndex, g_igiMainZoneTooltip3);
        break;
    case 27:
        IgiDisp_DrawZoneTooltip(zoneIndex, g_igiMainZoneTooltip4);
        break;
    case 28:
        IgiDisp_DrawZoneTooltip(zoneIndex, g_igiMainZoneTooltip5);
        break;
    case 29:
        IgiDisp_DrawZoneTooltip(zoneIndex, g_igiMainZoneTooltip6);
        break;
    case 43: {
        int zoneX = zones[zoneIndex].lx;
        int anchorX = zoneX - 5;
        int anchorY = zones[zoneIndex].ly +
                      (zones[zoneIndex].ry - zones[zoneIndex].ly + 1) / 2;
        if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam) {
            BuildingType *upgradeType = g_igiSelectedBuilding->type->upgradeType;
            if (upgradeType) {
                sprintf(g_igiTooltipBuffer,
                        DR_STR(g_igiFmtNameCostUpgrade, "%s %dc"),
                        upgradeType->description, upgradeType->cost);
                if (Building_CanUpgrade(g_igiSelectedBuilding)) {
                    DRAW_LEFT_TOOLTIP(anchorX, anchorY, zoneX,
                                      reinterpret_cast<const unsigned char *>(
                                          g_igiTooltipBuffer));
                } else {
                    IgiDisp_DrawPrereqTooltip(
                        anchorX, anchorY, zoneX, g_igiTooltipBuffer,
                        g_igiSelectedBuilding->type->upgradeType->prereqId);
                }
            } else {
                DRAW_LEFT_TOOLTIP(anchorX, anchorY, zoneX,
                                  g_igiTooltipNoUpgrade);
            }
        } else {
            DRAW_LEFT_TOOLTIP(anchorX, anchorY, zoneX,
                              g_igiTooltipUpgradeButton);
        }
        break;
    }
    case 44:
        if (g_igiHoverActive) {
            if (g_igiActiveBuildTab != 0 && g_igiActiveBuildTab != 2) {
                if (g_igiActiveBuildTab == 1 || g_igiActiveBuildTab == 3) {
                    BuildingType *entry =
                        static_cast<BuildingType *>(g_igiHoveredEntry);
                    int y = g_igiHoverY + 16;
                    if (y <= zones[44].ly) {
                        y = zones[44].ly;
                    }
                    if (y >= zones[44].ry) {
                        y = zones[44].ry;
                    }
                    unsigned short anchorY = static_cast<unsigned short>(y);
                    sprintf(g_igiTooltipBuffer,
                            DR_STR(g_igiFmtNameCostBuilding, "%s %dc"),
                            entry->description, entry->cost);
                    if (!Prereq_CanBuild(entry->prereqId, g_viewTeam)) {
                        IgiDisp_DrawPrereqTooltip(g_igiHoverX - 5, anchorY,
                                                  g_igiHoverX + 7,
                                                  g_igiTooltipBuffer,
                                                  entry->prereqId);
                    } else {
                        DRAW_LEFT_TOOLTIP(g_igiHoverX - 5, anchorY,
                                          g_igiHoverX + 7,
                                          reinterpret_cast<const unsigned char *>(
                                              g_igiTooltipBuffer));
                    }
                }
            } else {
                UnitType *entry =
                    static_cast<UnitType *>(g_igiHoveredEntry);
                int y = g_igiHoverY + 16;
                if (y <= zones[44].ly) {
                    y = zones[44].ly;
                }
                if (y >= zones[44].ry) {
                    y = zones[44].ry;
                }
                unsigned short anchorY = static_cast<unsigned short>(y);
                unsigned short unitCost =
                    *reinterpret_cast<const unsigned short *>(entry->unknown1a0 + 8);
                sprintf(g_igiTooltipBuffer,
                        DR_STR(g_igiFmtNameCostUnit, "%s %dc"),
                        entry->symbol, (int)unitCost);
                if (!Prereq_CanBuild(entry->prereqId, g_viewTeam)) {
                    IgiDisp_DrawPrereqTooltip(g_igiHoverX - 5, anchorY,
                                              g_igiHoverX + 7,
                                              g_igiTooltipBuffer,
                                              entry->prereqId);
                } else {
                    DRAW_LEFT_TOOLTIP(g_igiHoverX - 5, anchorY, g_igiHoverX + 7,
                                      reinterpret_cast<const unsigned char *>(
                                          g_igiTooltipBuffer));
                }
            }
        }
        break;
    case 95:
        if (g_igiWaterTooltipAmount > 0) {
            sprintf(g_igiTooltipBuffer, g_igiTooltipWaterFormat,
                    g_igiWaterTooltipAmount);
            int zoneX = zones[zoneIndex].lx;
            int anchorY = zones[zoneIndex].ly +
                          (zones[zoneIndex].ry - zones[zoneIndex].ly + 1) / 2;
            int anchorX = zoneX - 5;
            DRAW_LEFT_TOOLTIP(anchorX, anchorY, zoneX,
                              reinterpret_cast<const unsigned char *>(
                                  g_igiTooltipBuffer));
        }
        break;
    }
}

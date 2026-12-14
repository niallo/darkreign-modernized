#include "graph_draw.h"
#include "battle_camera.h"
#include "battle_interaction.h"
#include "display_menu.h"
// LP64 override for src/igi_disp_update_display.cpp (RVA 0x317f0).
// Widens g_igiCurrentSelection, provisional_mouse_unit_346f70, and
// provisional_mouse_building_346f74 from 32-bit int to void* so clearing them
// at lines 106-107 zeroes all 64 bits instead of leaving a corrupted upper half.

#include "igizone.h"
#include "slist.h"

struct MinimapBounds {
    unsigned short x;
    unsigned short y;
    unsigned short width;
    unsigned short height;
};

extern "C" {
extern void *g_igiSelectedUnit;             // RVA 0x343d80 (_g_igiCurrentSelection)
extern int g_igiActionMode;                          // RVA 0x343ce4 (_igi_343ce4)
extern int g_igiOrderMode;                    // RVA 0x343ce0 (_g_igiDisplayMode)
extern unsigned char igidisp_flag_343d91;       // RVA 0x343d91 (_igidisp_flag_343d91)

extern int g_igiMouseX;                         // RVA 0x346f58 (_g_igiMouseX)
extern int g_igiMouseY;                         // RVA 0x346f5c (_g_igiMouseY)
extern int g_igiMouseButtons;                   // RVA 0x346f60 (_g_igiMouseButtons)
extern int g_igiSampledMouseButtons;            // RVA 0x346f64 (proposed _g_igiSampledMouseButtons)
extern unsigned short g_igiMouseTileX;          // RVA 0x346f68 (_g_igiMouseTileX)
extern unsigned short g_igiMouseTileY;          // RVA 0x346f6a (_g_igiMouseTileY)
extern int g_igiMouseButtonMask;                // RVA 0x346f6c (proposed _g_igiKeyModifiers)
extern void *provisional_mouse_unit_346f70;     // RVA 0x346f70 (_provisional_mouse_unit_346f70)
extern void *provisional_mouse_building_346f74; // RVA 0x346f74 (_provisional_mouse_building_346f74)
extern void *g_igiMode3HoverTarget;             // RVA 0x346f78 (_g_igiMode3HoverTarget)
extern GraphBitmap *g_graphBackBuffer;
extern int g_igiCapturedZone;
extern int g_igiActiveZone;                     // RVA 0x346f7c (_g_igiActiveZone)
extern void *g_igiHoveredEntry;                 // RVA 0x346f80 (_g_igiHoveredEntry)
extern unsigned char g_igiHoverActive;          // RVA 0x346f84 (_g_igiHoverActive)
extern unsigned char g_igiScrolledThisTick;     // RVA 0x346fa4 (_g_igiScrolledThisTick)
extern unsigned char g_igiEventProcessed;       // RVA 0x346fe8 (_g_igiEventProcessed)

extern int minimapOffsetX;                      // RVA 0x347134 (_minimapOffsetX)
extern int minimapOffsetY;                      // RVA 0x347138 (_minimapOffsetY)
MinimapBounds minimapBounds = {};             // RVA 0x34713c (_minimapBounds)
extern int g_igiActiveBuildTab;                 // RVA 0x347144 (_g_igiActiveBuildTab)
extern Slist *g_igiBuildListBoxes[4];            // RVA 0x34714c (_g_igiBuildListBoxes)

void __fastcall IgiEvnt_RefreshSelectedUnit(void);              // RVA 0xabd90
void __fastcall Igievnt_RefreshSelectedBuilding(void);          // RVA 0xac350
void __fastcall IgiEvnt_SetMode(int mode);                      // RVA 0xade00
void __fastcall IgiBuild_SetActiveTab(int tab);                   // RVA 0xae100
void __fastcall Mouse_SamplePollPoint(int *x, int *y, int *buttons); // RVA 0x860d0
int __fastcall Key_GetModifiers(void);                          // RVA 0x25260
int __fastcall IgiZone_FindAtPoint(int x, int y);               // RVA 0x66910
void __fastcall IgiDisp_RefreshDirtyPanels(void);               // RVA 0x31220
void __fastcall IgiZone_NotifyActiveReverse(int arg);           // RVA 0x669e0
void __fastcall IgiDisp_DrawActiveZoneTooltip(int zoneId);      // RVA 0x2d7c0
void __fastcall provisional_sub_2aec0(void);                    // RVA 0x2aec0
int __fastcall Mouse_IsCursorVisible(void);                     // RVA 0x86de0
void __fastcall Igidisp_UpdateCursor(void);                     // RVA 0x313d0
void __fastcall BackBuffer_Present(void);                       // RVA 0x9cd80

// A tooltip may cross the original x=448 split in either direction.
// Give it a contiguous view of the pixels under its legacy coordinates.
static void drawTooltip(int zone) {
    if (!battleLayout.extra() || zone == 0x25) {
        IgiDisp_DrawActiveZoneTooltip(zone);
        return;
    }
    auto *screen = Graph_GetDrawBitmap();
    static unsigned char canvas[BattleLayout::height][BattleLayout::classic];
    GraphBitmap surface{canvas[0], 1, BattleLayout::classic, BattleLayout::height};
    const int shift = zones[zone].lx >= BattleSize ? battleLayout.extra() : 0;
    const int left = BattleSize - shift;
    const int count = std::min(battleLayout.extra(), surface.width - left);
    for (int y = 0; y < surface.height; ++y) {
        auto *row = screen->pixels + y * screen->width;
        std::copy_n(row + shift, left, canvas[y]);
        std::copy_n(battleOverlay[y] + BattleSize, count, canvas[y] + left);
        std::copy_n(row + BattleSize, surface.width - left - count, canvas[y] + left + count);
    }
    g_graphBackBuffer = &surface;
    IgiDisp_DrawActiveZoneTooltip(zone);
    g_graphBackBuffer = screen;
    for (int y = 0; y < surface.height; ++y) {
        auto *row = screen->pixels + y * screen->width;
        std::copy_n(canvas[y], left, row + shift);
        std::copy_n(canvas[y] + left, count, battleOverlay[y] + BattleSize);
        std::copy_n(canvas[y] + left + count, surface.width - left - count, row + BattleSize);
    }
}

void __fastcall IgiDisp_UpdateDisplay(void) {
    int prevZone;

    BattleUpdate();
    IgiEvnt_RefreshSelectedUnit();
    Igievnt_RefreshSelectedBuilding();

    if (g_igiSelectedUnit == 0) {
        switch (g_igiActionMode) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            IgiEvnt_SetMode(0);
            break;
        case 9:
        case 10:
            IgiEvnt_SetMode(0);
            break;
        default:
            break;
        }

        if (g_igiOrderMode == 1 && g_igiActiveBuildTab == 1) {
            IgiBuild_SetActiveTab(0);
        }
    }

    Mouse_SamplePollPoint(&g_igiMouseX, &g_igiMouseY, &g_igiSampledMouseButtons);
    g_igiMouseButtonMask = Key_GetModifiers();
    if (g_igiEventProcessed != 0) {
        g_igiMouseButtons = g_igiSampledMouseButtons;
    }

    prevZone = g_igiActiveZone;
    g_igiActiveZone = IgiZone_FindAtPoint(g_igiMouseX, g_igiMouseY);

    g_igiMouseX = battleLayout.pollX(g_igiMouseX, g_igiMouseY, g_igiCapturedZone == 0x25);
    g_igiMouseTileX = 0;
    g_igiHoveredEntry = 0;
    g_igiMouseTileY = 0;
    g_igiHoverActive = 0;
    provisional_mouse_unit_346f70 = 0;
    provisional_mouse_building_346f74 = 0;
    g_igiMode3HoverTarget = 0;

    switch (g_igiActiveZone) {
    case 0x24: {
        int mapX = g_igiMouseX - (int)minimapBounds.x + minimapOffsetX;
        if (mapX <= 0) {
            mapX = 1;
        }
        if (mapX >= g_mapWidth) {
            mapX = g_mapWidth - 1;
        }
        g_igiMouseTileX = (unsigned short)((unsigned short)mapX / (unsigned short)24);

        int mapY = minimapOffsetY - (int)minimapBounds.y + g_igiMouseY;
        if (mapY <= 0) {
            mapY = 1;
        }
        if (g_mapHeight <= mapY) {
            mapY = g_mapHeight - 1;
        }
        g_igiMouseTileY = (unsigned short)((unsigned short)mapY / (unsigned short)24);
        break;
    }
    case 0x25: {
        g_igiMouseTileX = BattleOrderTile(MapView_ScreenToWorldX(g_igiMouseX), g_mapWidth);
        g_igiMouseTileY = BattleOrderTile(MapView_ScreenToWorldY(g_igiMouseY), g_mapHeight);
        break;
    }
    case 0x2c:
        Slist_GetItemAtPoint(g_igiBuildListBoxes[g_igiActiveBuildTab],
                             g_igiMouseX, g_igiMouseY, 0, &g_igiHoveredEntry, 0);
        break;
    default:
        break;
    }

    zones[g_igiActiveZone].flag16 = 1;
    zones[prevZone].flag16 = 1;

    IgiDisp_RefreshDirtyPanels();
    IgiZone_NotifyActiveReverse(0);

    if (igidisp_flag_343d91 != 0 && g_igiActiveZone != 0) {
        drawTooltip(g_igiActiveZone);
    }

    provisional_sub_2aec0();
    dr_display_draw();

    if (Mouse_IsCursorVisible() != 0) {
        Igidisp_UpdateCursor();
    }

    BackBuffer_Present();

    g_igiEventProcessed = 0;
    g_igiScrolledThisTick = 0;
}
}

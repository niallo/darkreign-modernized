#include "strategic_icons.h"
#include "battle_interaction.h"
#include "pending_event.h"
#include "trail.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0xbfba0, 0xbfdcd) (557 bytes).
// Provisional symbol: provisional_sub_bfba0 (semantic: IgiEvnt_DispatchInputEvent).
// Source unit: Igievnt.c (in-game interface input event dispatch).
// Calling convention: void __fastcall IgiEvnt_DispatchInputEvent(const PendingEvent *event)
//   Verified at sole direct caller RVA 0xbfe6d: lea ecx, [ebp-0x24]; call 0x4bfba0.
// External dependencies:
//   - 17 bound symbols resolved via config/bindings.json
//   - 12 unbound symbols (7 callees, 5 globals) declared with semantic names for binding review.

extern "C" {
// Unbound callees (recorded in missing_bindings)
void *__fastcall MapView_FindUnitAtPixel(int pixelX, int pixelY);     // RVA 0x28bb0
void *__fastcall MapView_FindBuildingAtPixel(int pixelX, int pixelY); // RVA 0x28c80
int __fastcall Minimap_ScreenToTileX(int screenX);                    // RVA 0x2bdd0
int __fastcall Minimap_ScreenToTileY(int screenY);                    // RVA 0x2be00
int __fastcall IgiZone_FindAtPoint(int x, int y);                     // RVA 0x66910
void __fastcall IgiZone_DispatchEvent(int zoneId, int eventCode);     // RVA 0x66960
void __fastcall IgiEvnt_HandleKeyEvent(void);                         // RVA 0xbb9a0

// Bound globals (config/bindings.json)
extern int g_mapWidth;            // RVA 0x1e5a7c
extern int g_mapHeight;           // RVA 0x1e5a80
extern int g_igiOrderMode;            // RVA 0x343ce0 (current IGI interaction mode)
extern int g_igiCapturedZone;            // RVA 0x343cf8 (captured/modal zone ID)
extern int g_igiInputMouseX;            // RVA 0x346fb8 (current event mouse X)
extern int g_igiInputMouseY;            // RVA 0x346fbc (current event mouse Y)
extern int g_igiInputEventType;            // RVA 0x346fc0 (current event type)
extern int igi_346fcc;            // RVA 0x346fcc (current event param +0x18)
extern unsigned short igi_346fd4; // RVA 0x346fd4 (current event world pixel X)
extern unsigned short igi_346fd6; // RVA 0x346fd6 (current event world pixel Y)
extern unsigned short igi_346fd8; // RVA 0x346fd8 (current event map tile X)
extern unsigned short igi_346fda; // RVA 0x346fda (current event map tile Y)
extern void *igi_346fdc;          // RVA 0x346fdc (hovered unit pointer)
extern void *igi_346fe0;          // RVA 0x346fe0 (hovered building pointer)
extern int igi_346fe4;            // RVA 0x346fe4 (hovered mode-3 target)

// Unbound globals (recorded in missing_bindings)
extern TrailList g_igiPendingTrail;
extern TrailList *g_igiSelectedTrail;
TrailWaypoint *__fastcall provisional_Trail_c_routine_at_0x56f40(TrailList *, int, int);
extern unsigned char g_igiEventKeyChar;    // RVA 0x346fc4
extern int g_igiEventKeyCode;              // RVA 0x346fc8
extern int g_igiEventZone;                 // RVA 0x346fd0
extern unsigned char g_igiEventProcessed;  // RVA 0x346fe8
}

extern "C" void __fastcall IgiEvnt_DispatchInputEvent(const PendingEvent *event)
{
    g_igiEventProcessed = 1;
    g_igiInputMouseX = event->x;
    g_igiInputMouseY = event->y;
    g_igiInputEventType = event->flags;
    g_igiEventKeyChar = event->ascii;
    g_igiEventKeyCode = event->scanCode;
    igi_346fcc = event->modifiers;

    g_igiEventZone = IgiZone_FindAtPoint(g_igiInputMouseX, g_igiInputMouseY);

    g_igiInputMouseX = battleLayout.widgetX(g_igiInputMouseX);
    igi_346fd8 = 0;
    igi_346fdc = 0;
    igi_346fda = 0;
    igi_346fe0 = 0;
    igi_346fe4 = 0;

    switch (g_igiEventZone) {
    case 0x24:
        igi_346fd8 = (unsigned short)Minimap_ScreenToTileX(g_igiInputMouseX);
        igi_346fda = (unsigned short)Minimap_ScreenToTileY(g_igiInputMouseY);
        igi_346fdc = MapView_FindUnitAtPixel((int)igi_346fd8 * 24, (int)igi_346fda * 24);
        igi_346fe0 = MapView_FindBuildingAtPixel((int)igi_346fd8 * 24, (int)igi_346fda * 24);
        break;

    case 0x25:
    {
        unsigned short worldPixelX = MapView_ScreenToWorldX(g_igiInputMouseX);
        unsigned short worldPixelY = MapView_ScreenToWorldY(g_igiInputMouseY);
        igi_346fdc = strategic::pick(g_igiInputMouseX, g_igiInputMouseY);
        if (!igi_346fdc) igi_346fdc = MapView_FindUnitAtPixel(worldPixelX, worldPixelY);
        igi_346fe0 = MapView_FindBuildingAtPixel(worldPixelX, worldPixelY);

        igi_346fd4 = worldPixelX;
        igi_346fd6 = worldPixelY;
        igi_346fd8 = BattleOrderTile(worldPixelX, g_mapWidth);
        igi_346fda = BattleOrderTile(worldPixelY, g_mapHeight);

        if (g_igiOrderMode == 3) {
            // The animated camera or pointer may have moved since the last
            // hover pass. Resolve the event tile before choosing drag vs add.
            TrailList *trail = g_igiPendingTrail.head ? &g_igiPendingTrail : g_igiSelectedTrail;
            igi_346fe4 = trail && provisional_Trail_c_routine_at_0x56f40(trail, igi_346fd8, igi_346fda);
        }
        break;
    }
    }

    if (g_igiCapturedZone != 0) {
        IgiZone_DispatchEvent(g_igiCapturedZone, 2);
        return;
    }
    if (g_igiInputEventType == 0x80) {
        IgiEvnt_HandleKeyEvent();
        return;
    }
    if (g_igiEventZone != 0) {
        IgiZone_DispatchEvent(g_igiEventZone, 2);
    }
}

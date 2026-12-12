// GOG 2.1.0.46 DKREIGN.EXE RVA [0xbfba0, 0xbfdcd) (557 bytes).
// Provisional symbol: provisional_sub_bfba0 (semantic: IgiEvnt_DispatchInputEvent).
// Source unit: Igievnt.c (in-game interface input event dispatch).
// Calling convention: void __fastcall IgiEvnt_DispatchInputEvent(const IgiInputEvent *event)
//   Verified at sole direct caller RVA 0xbfe6d: lea ecx, [ebp-0x24]; call 0x4bfba0.
// External dependencies:
//   - 17 bound symbols resolved via config/bindings.json
//   - 12 unbound symbols (7 callees, 5 globals) declared with semantic names for binding review.

struct IgiInputEvent {
    int type;               // +0x00 (0x80 = keyboard/hotkey event)
    int mouseX;             // +0x04
    int mouseY;             // +0x08
    int field0c;            // +0x0c
    unsigned char keyChar;  // +0x10
    unsigned char pad11[3]; // +0x11..+0x13
    int keyCode;            // +0x14
    int param18;            // +0x18
};

extern "C" {
// Bound callees (config/bindings.json)
unsigned short __fastcall MapView_ScreenToWorldX(int screenX); // RVA 0x28aa0 (screen X -> clamped world pixel X)
unsigned short __fastcall MapView_ScreenToWorldY(int screenY); // RVA 0x28ad0 (screen Y -> clamped world pixel Y)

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
extern int g_igiMode3HoverTarget;          // RVA 0x346f78
extern unsigned char g_igiEventKeyChar;    // RVA 0x346fc4
extern int g_igiEventKeyCode;              // RVA 0x346fc8
extern int g_igiEventZone;                 // RVA 0x346fd0
extern unsigned char g_igiEventProcessed;  // RVA 0x346fe8
}

extern "C" void __fastcall IgiEvnt_DispatchInputEvent(const IgiInputEvent *event)
{
    g_igiEventProcessed = 1;
    g_igiInputMouseX = event->mouseX;
    g_igiInputMouseY = event->mouseY;
    g_igiInputEventType = event->type;
    g_igiEventKeyChar = event->keyChar;
    g_igiEventKeyCode = event->keyCode;
    igi_346fcc = event->param18;

    g_igiEventZone = IgiZone_FindAtPoint(g_igiInputMouseX, g_igiInputMouseY);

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
        igi_346fdc = MapView_FindUnitAtPixel(worldPixelX, worldPixelY);
        igi_346fe0 = MapView_FindBuildingAtPixel(worldPixelX, worldPixelY);

        int tileX = (unsigned short)((worldPixelX + 12) / 24);
        if (tileX >= g_mapWidth - 1) {
            tileX = g_mapWidth - 1;
        }
        if (tileX <= 1) {
            tileX = 1;
        }
        igi_346fd8 = (unsigned short)tileX;

        int tileY = (unsigned short)((worldPixelY + 12) / 24);
        if (tileY >= g_mapHeight - 1) {
            tileY = g_mapHeight - 1;
        }
        if (tileY <= 1) {
            tileY = 1;
        }
        igi_346fd4 = worldPixelX;
        igi_346fd6 = worldPixelY;
        igi_346fda = (unsigned short)tileY;

        if (g_igiOrderMode == 3) {
            igi_346fe4 = g_igiMode3HoverTarget;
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

// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xba150, 0xba43a) (746 bytes).
// Source unit: Igievnt.c (save/load list box zone 9 callback, registered by
// IgiEvnt_InitMenuZones at RVA 0xbe78d).
// Queue/Semantic symbol: IgiEvnt_OnSaveListZone (@IgiEvnt_OnSaveListZone@4).
//
// Handles zone 9 (save-game Slist) lifecycle and mouse events:
//   eventCode == 0: invalidate and redraw zone 9.
//   eventCode == 1: while right-drag scrolling (igi_343cec == 3), either scroll
//                   the save list by vertical cursor delta from zone center and
//                   recenter the cursor (when drag active, igi_343cf4 != 0), or
//                   activate drag scrolling once cursor moves >3 px from the
//                   recorded start position; then clear list selection (-1).
//   eventCode == 2: dispatch input events:
//     - 0x20  (right button down): if no modal/drag lock is active, clip cursor
//             to zone 9, record drag origin, set igi_343cec = 3, igi_343cf4 = 0.
//     - 0x200 (left button click): select item at cursor; if valid, copy its
//             filename into g_igiSaveFilenameBuf.
//     - 0x400 (right button up): if igi_343cec == 3, restore full-screen cursor
//             clip (0, 0, 639, 479); if drag occurred, restore cursor position
//             and show cursor, otherwise reset g_igiSaveFilenameBuf to "dark";
//             clear igi_343cec = 0.

#include <stdlib.h>
#include <string.h>
#include "igizone.h"
#include "retail_strings.h"

struct Slist;

extern "C" {
// Bound callees (config/claims.json and config/bindings.json)
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);               // RVA 0x35510
int __fastcall Slist_SelectAtPoint(Slist *list, int x, int y, int toggle); // RVA 0x355e0
void __fastcall ListBox_SetSelectedIndex(Slist *list, int index);       // RVA 0x35810
int __fastcall Slist_GetItemAtPoint(Slist *list, int x, int y,
                                    char **outText, void **outData,
                                    int *outItemId);                    // RVA 0x35a40
void __fastcall Mouse_SetClipBounds(int x1, int y1, int x2, int y2);    // RVA 0x85f60
void __fastcall Mouse_SetPosition(int x, int y);                        // RVA 0x85fe0
void __fastcall Mouse_ShowCursor(void);                                 // RVA 0x86d70
void __fastcall Mouse_HideCursor(void);                                 // RVA 0x86d90

// Bound globals (config/bindings.json)
extern int g_igiMapDragMode;                    // RVA 0x343ce8 (modal/drag lock 1)
extern int g_igiListDragMode;                    // RVA 0x343cec (modal/drag lock 2; 3 = save-list drag)
extern unsigned short g_igiDragAnchorX;         // RVA 0x343cf0 (drag origin X)
extern unsigned short g_igiDragAnchorY;         // RVA 0x343cf2 (drag origin Y)
extern unsigned char g_igiDragActive;          // RVA 0x343cf4 (drag threshold crossed flag)
extern int g_igiPollMouseX;                    // RVA 0x346fac (live cursor X)
extern int g_igiPollMouseY;                    // RVA 0x346fb0 (live cursor Y)
extern int g_igiInputMouseX;              // RVA 0x346fb8 (input event mouse X)
extern int g_igiInputMouseY;              // RVA 0x346fbc (input event mouse Y)
extern int g_igiInputEventType;           // RVA 0x346fc0 (input event type)
extern Slist *g_igiSaveListBox;           // RVA 0x3474fc (save-game Slist instance)
extern char g_igiSaveFilenameBuf[];       // RVA 0x347500 (save filename buffer)

// Unbound .data string (recorded in missing_bindings)
extern const char g_igiSaveDefaultName[]; // RVA 0x1f9e0c: "dark"
}

extern "C" void __fastcall IgiEvnt_OnSaveListZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        IgiZone_Invalidate(9);
        Igidisp_DrawZone(9);
        return;

    case 1:
        if (g_igiListDragMode == 3) {
            if (g_igiDragActive) {
                Slist_Scroll(
                    g_igiSaveListBox,
                    0,
                    g_igiPollMouseY - (zones[9].ly + (zones[9].ry - zones[9].ly + 1) / 2));
                Mouse_SetPosition(
                    zones[9].lx + (zones[9].rx - zones[9].lx + 1) / 2,
                    zones[9].ly + (zones[9].ry - zones[9].ly + 1) / 2);
            } else if (abs(g_igiPollMouseX - (int)g_igiDragAnchorX) > 3 ||
                       abs(g_igiPollMouseY - (int)g_igiDragAnchorY) > 3) {
                g_igiDragAnchorX = (unsigned short)g_igiPollMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiPollMouseY;
                Mouse_HideCursor();
                Mouse_SetPosition(
                    zones[9].lx + (zones[9].rx - zones[9].lx + 1) / 2,
                    zones[9].ly + (zones[9].ry - zones[9].ly + 1) / 2);
                g_igiDragActive = 1;
            }
        }
        ListBox_SetSelectedIndex(g_igiSaveListBox, -1);
        return;

    case 2:
        switch (g_igiInputEventType) {
        case 0x20:
            if (!g_igiMapDragMode && !g_igiListDragMode) {
                Mouse_SetClipBounds(zones[9].lx, zones[9].ly, zones[9].rx, zones[9].ry);
                g_igiDragAnchorX = (unsigned short)g_igiInputMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiInputMouseY;
                g_igiListDragMode = 3;
                g_igiDragActive = 0;
            }
            return;

        case 0x200:
            if (Slist_SelectAtPoint(g_igiSaveListBox, g_igiInputMouseX, g_igiInputMouseY, 1) != -1) {
                char *selectedName;
                Slist_GetItemAtPoint(g_igiSaveListBox, g_igiInputMouseX, g_igiInputMouseY,
                                     &selectedName, 0, 0);
                strcpy(g_igiSaveFilenameBuf, selectedName);
            }
            return;

        case 0x400:
            if (g_igiListDragMode == 3) {
                Mouse_SetClipBounds(0, 0, 0x27f, 0x1df);
                if (g_igiDragActive) {
                    Mouse_SetPosition(g_igiDragAnchorX, g_igiDragAnchorY);
                    Mouse_ShowCursor();
                } else {
                    memcpy(g_igiSaveFilenameBuf, DR_STR(g_igiSaveDefaultName, "dark"), 5);
                }
                g_igiListDragMode = 0;
            }
            return;
        }
        return;
    }
}

// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb44a0, 0xb479c) (764 bytes).
// Callback registered for zone 4 (chat target list box) in IgiEvnt_InitMainZones (0xbde40).
// Queue symbol: @IgiEvnt_OnChatTargetListZone@4
#include <stdlib.h>

#include "igizone.h"
#include "igievnt_button_callbacks.h"

extern "C" {
int __fastcall Slist_Scroll(void *listBox, int dx, int dy);
int __fastcall Slist_SelectAtPoint(void *listBox, int x, int y, int toggle);
void __fastcall IgiZone_SetStatus(int zoneId, int status);
void __fastcall Mouse_SetClipBounds(int x1, int y1, int x2, int y2);
void __fastcall Mouse_SetPosition(int x, int y);
void __fastcall Mouse_ShowCursor(void);
void __fastcall Mouse_HideCursor(void);
void __fastcall IgiEvent_SendChatMessage(char *targetName);

// Drag-scroll state and polled cursor coordinates in .data:
extern int g_igiMapDragMode;            // RVA 0x343ce8
extern int g_igiListDragMode;           // RVA 0x343cec
extern unsigned short g_igiDragAnchorX; // RVA 0x343cf0
extern unsigned short g_igiDragAnchorY; // RVA 0x343cf2
extern unsigned char g_igiDragActive;   // RVA 0x343cf4
extern int g_igiPollMouseX;             // RVA 0x346fac
extern int g_igiPollMouseY;             // RVA 0x346fb0

void __fastcall IgiEvnt_OnChatTargetListZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        IgiZone_Invalidate(4);
        Igidisp_DrawZone(4);
        break;

    case 1:
        if (g_igiMapDragMode == 6) {
            if (g_igiDragActive) {
                Slist_Scroll(
                    zones[4].listBox,
                    (short)(g_igiPollMouseX -
                            (zones[4].lx +
                             (zones[4].rx - zones[4].lx + 1) / 2)),
                    (short)(g_igiPollMouseY -
                            (zones[4].ly +
                             (zones[4].ry - zones[4].ly + 1) / 2)));
                Mouse_SetPosition(
                    zones[4].lx + (zones[4].rx - zones[4].lx + 1) / 2,
                    zones[4].ly + (zones[4].ry - zones[4].ly + 1) / 2);
            } else if (abs(g_igiPollMouseX - g_igiDragAnchorX) > 3 ||
                       abs(g_igiPollMouseY - g_igiDragAnchorY) > 3) {
                g_igiDragAnchorX = (unsigned short)g_igiPollMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiPollMouseY;
                Mouse_HideCursor();
                Mouse_SetPosition(
                    zones[4].lx + (zones[4].rx - zones[4].lx + 1) / 2,
                    zones[4].ly + (zones[4].ry - zones[4].ly + 1) / 2);
                g_igiDragActive = 1;
            }
        }
        break;

    case 2:
        switch (g_igiInputEventType) {
        case 0x20:
            if (!g_igiMapDragMode && !g_igiListDragMode) {
                Mouse_SetClipBounds(zones[4].lx, zones[4].ly, zones[4].rx,
                                    zones[4].ry);
                g_igiDragAnchorX = (unsigned short)g_igiInputMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiInputMouseY;
                g_igiMapDragMode = 6;
                g_igiDragActive = 0;
            }
            break;

        case 0x200:
            Slist_SelectAtPoint(zones[4].listBox, g_igiInputMouseX,
                                g_igiInputMouseY, 0);
            break;

        case 0x400:
            if (g_igiMapDragMode == 6) {
                Mouse_SetClipBounds(0, 0, 639, 479);
                g_igiMapDragMode = 0;
                if (g_igiDragActive) {
                    Mouse_SetPosition(g_igiDragAnchorX, g_igiDragAnchorY);
                    Mouse_ShowCursor();
                }
            }
            break;

        case 0x2000: {
            char *selectedTarget;
            if (ListBox_GetSelectedItem(zones[4].listBox, &selectedTarget, 0,
                                        0) != -1) {
                IgiEvent_SendChatMessage(selectedTarget);
            }
            IgiZone_SetStatus(4, 0);
            break;
        }
        }
        break;

    case 3:
        Slist_Scroll(zones[4].listBox, 0, 0);
        break;
    }
}
}

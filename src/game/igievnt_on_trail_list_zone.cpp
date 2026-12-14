#include "battle_layout.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb7ac0, 0xb7e34) (884 bytes).
// Callback registered for zone 0x42 (trails list box) in IgiEvnt_InitTrailZones (0xbee20).
// Queue symbol: @IgiEvnt_OnTrailListZone@4
#include <stdlib.h>
#include <string.h>

#include "igizone.h"
#include "igievnt_button_callbacks.h"

extern "C" {
int __fastcall Slist_Scroll(void *listBox, int dx, int dy);
int __fastcall Slist_SelectAtPoint(void *listBox, int x, int y, int toggle);
void __fastcall Mouse_SetClipBounds(int x1, int y1, int x2, int y2);
void __fastcall Mouse_SetPosition(int x, int y);
void __fastcall Mouse_ShowCursor(void);
void __fastcall Mouse_HideCursor(void);

// Drag-scroll state and polled cursor coordinates in .data:
extern int g_igiMapDragMode;            // RVA 0x343ce8 (legacy _igi_343ce8)
extern int g_igiListDragMode;           // RVA 0x343cec (legacy _igi_343cec)
extern unsigned short g_igiDragAnchorX; // RVA 0x343cf0 (legacy _igi_343cf0)
extern unsigned short g_igiDragAnchorY; // RVA 0x343cf2 (legacy _igi_343cf2)
extern unsigned char g_igiDragActive;   // RVA 0x343cf4 (legacy _igi_343cf4)
extern int g_igiPollMouseX;             // RVA 0x346fac (legacy _igi_346fac)
extern int g_igiPollMouseY;             // RVA 0x346fb0 (legacy _igi_346fb0)

void __fastcall IgiEvnt_OnTrailListZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        Igidisp_DrawZone(0x42);
        break;

    case 1:
        if (g_igiListDragMode == 2) {
            if (g_igiDragActive) {
                Slist_Scroll(
                    g_igiTrailListBox,
                    0,
                    g_igiPollMouseY -
                        (zones[0x42].ly +
                         (zones[0x42].ry - zones[0x42].ly + 1) / 2));
                Mouse_SetPosition(battleLayout.extra() +
                    zones[0x42].lx +
                        (zones[0x42].rx - zones[0x42].lx + 1) / 2,
                    zones[0x42].ly +
                        (zones[0x42].ry - zones[0x42].ly + 1) / 2);
            } else if (abs(g_igiPollMouseX - g_igiDragAnchorX) > 3 ||
                       abs(g_igiPollMouseY - g_igiDragAnchorY) > 3) {
                g_igiDragAnchorX = (unsigned short)g_igiPollMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiPollMouseY;
                Mouse_HideCursor();
                Mouse_SetPosition(battleLayout.extra() +
                    zones[0x42].lx +
                        (zones[0x42].rx - zones[0x42].lx + 1) / 2,
                    zones[0x42].ly +
                        (zones[0x42].ry - zones[0x42].ly + 1) / 2);
                g_igiDragActive = 1;
            }
        }
        break;

    case 2:
        switch (g_igiInputEventType) {
        case 0x20:
            if (!g_igiMapDragMode && !g_igiListDragMode) {
                Mouse_SetClipBounds(zones[0x42].lx, zones[0x42].ly,
                                    zones[0x42].rx, zones[0x42].ry);
                g_igiDragAnchorX = (unsigned short)g_igiInputMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiInputMouseY;
                g_igiListDragMode = 2;
                g_igiDragActive = 0;
            }
            break;

        case 0x200: {
            int clickedIndex = Slist_SelectAtPoint(
                g_igiTrailListBox, g_igiInputMouseX, g_igiInputMouseY, 1);
            if (clickedIndex == g_igiSelectedTrailIndex) {
                clickedIndex = -1;
            }
            ListBox_SetSelectedIndex(g_igiTrailListBox, clickedIndex);
            g_igiSelectedTrailIndex = ListBox_GetSelectedItem(
                g_igiTrailListBox, 0, 0, &g_igiSelectedGlobalTrailNum);
            if (g_igiSelectedTrailIndex == -1) {
                strcpy(g_igiTrailNameBuf, g_igiDefaultTrailName);
            } else {
                char *selectedTrailName;
                if (ListBox_GetSelectedItem(g_igiTrailListBox,
                                            &selectedTrailName, 0, 0) != -1) {
                    strcpy(g_igiTrailNameBuf, selectedTrailName);
                }
            }
            IgiZone_Invalidate(0x42);
            break;
        }

        case 0x400:
            if (g_igiListDragMode == 2) {
                Mouse_SetClipBounds(0, 0, 639, 479);
                if (g_igiDragActive) {
                    Mouse_SetPosition(battleLayout.extra() + g_igiDragAnchorX, g_igiDragAnchorY);
                    Mouse_ShowCursor();
                } else {
                    ListBox_SetSelectedIndex(g_igiTrailListBox, -1);
                    g_igiSelectedTrailIndex = ListBox_GetSelectedItem(
                        g_igiTrailListBox, 0, 0, &g_igiSelectedGlobalTrailNum);
                    if (g_igiSelectedTrailIndex == -1) {
                        strcpy(g_igiTrailNameBuf, g_igiDefaultTrailName);
                    } else {
                        char *selectedTrailName;
                        if (ListBox_GetSelectedItem(g_igiTrailListBox,
                                                    &selectedTrailName, 0,
                                                    0) != -1) {
                            strcpy(g_igiTrailNameBuf, selectedTrailName);
                        }
                    }
                    IgiZone_Invalidate(0x42);
                }
                g_igiListDragMode = 0;
            }
            break;
        }
        break;
    }
}
}

// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb3dc0, 0xb424a) (1162 bytes).
// Callback registered for zone 3 (chat/text list box) in IgiEvnt_InitMainZones.
// Queue symbol: @IgiEvnt_OnChatListZone@4
#include <ctype.h>
#include <stdlib.h>

#include "igizone.h"
#include "igievnt_button_callbacks.h"
#include "retail_strings.h"

extern "C" {
int __cdecl Debug_Log(const char *fmt, ...);
unsigned int __fastcall BlockChecksum(const void *data, int len);
void __fastcall Igidisp_CloseTextListBox(void);
int __fastcall Slist_Scroll(void *listBox, int dx, int dy);
int __fastcall Font_GetHeight(int fontId);
void __fastcall Mouse_SetClipBounds(int x1, int y1, int x2, int y2);
void __fastcall Mouse_SetPosition(int x, int y);
void __fastcall Mouse_ShowCursor(void);
void __fastcall Mouse_HideCursor(void);

// Drag-scroll state, input event fields, and Easter egg buffer in .data:
extern int g_igiChatEggLen;             // RVA 0x1f84c4
extern char g_igiChatEggBuf[260];       // RVA 0x30e3f0
extern int g_igiMapDragMode;            // RVA 0x343ce8
extern int g_igiListDragMode;           // RVA 0x343cec
extern unsigned short g_igiDragAnchorX; // RVA 0x343cf0
extern unsigned short g_igiDragAnchorY; // RVA 0x343cf2
extern unsigned char g_igiDragActive;   // RVA 0x343cf4
extern int g_igiPollMouseX;             // RVA 0x346fac
extern int g_igiPollMouseY;             // RVA 0x346fb0
extern unsigned char g_igiEventKeyChar; // RVA 0x346fc4
extern int g_igiEventKeyCode;           // RVA 0x346fc8

// Retail .data Easter egg message strings:
extern const char g_chatEggPositiveStr[];      // RVA 0x1f9a28
extern const char g_chatEggBabyComeBackStr[];  // RVA 0x1f9b88
extern const char g_chatEggBinsFullStr[];      // RVA 0x1f9a08
extern const char g_chatEggSoLongFishStr[];    // RVA 0x1f9b28
extern const char g_chatEggMelbourneBoyStr[];  // RVA 0x1f9b58
extern const char g_chatEggStarGruntStr[];     // RVA 0x1f9bc4
extern const char g_chatEggJungleStr[];        // RVA 0x1f9ba0
extern const char g_chatEggHeadlinesStr[];     // RVA 0x1f9b00
extern const char g_chatEggZwaggaBeastStr[];   // RVA 0x1f9abc
extern const char g_chatEggMagicShirtStr[];    // RVA 0x1f9bf8
extern const char g_chatEggFunLadStr[];        // RVA 0x1f9a88
extern const char g_chatEggGwaaarfixStr[];     // RVA 0x1f9a5c

void __fastcall IgiEvnt_OnChatListZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        IgiZone_Invalidate(3);
        Igidisp_DrawZone(3);
        break;

    case 1:
        if (g_igiMapDragMode == 5) {
            if (g_igiDragActive) {
                Slist_Scroll(zones[3].listBox,
                             (short)(g_igiPollMouseX - 224),
                             (short)(g_igiPollMouseY - 256));
                Mouse_SetPosition(224, 256);
            } else if (abs(g_igiPollMouseX - g_igiDragAnchorX) > 3 ||
                       abs(g_igiPollMouseY - g_igiDragAnchorY) > 3) {
                g_igiDragAnchorX = (unsigned short)g_igiPollMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiPollMouseY;
                Mouse_HideCursor();
                Mouse_SetPosition(224, 256);
                g_igiDragActive = 1;
            }
        }
        break;

    case 2:
        switch (g_igiInputEventType) {
        case 0x20:
            if (!g_igiMapDragMode && !g_igiListDragMode) {
                Mouse_SetClipBounds(zones[3].lx, zones[3].ly, zones[3].rx,
                                    zones[3].ry);
                g_igiDragAnchorX = (unsigned short)g_igiInputMouseX;
                g_igiDragAnchorY = (unsigned short)g_igiInputMouseY;
                g_igiMapDragMode = 5;
                g_igiDragActive = 0;
            }
            break;

        case 0x80:
            switch (g_igiEventKeyCode) {
            case 0x01:
                Igidisp_CloseTextListBox();
                break;

            case 0x1c:
                if (g_igiChatEggLen > 0) {
                    switch (BlockChecksum(g_igiChatEggBuf, g_igiChatEggLen)) {
                    case 0x0eca450e:
                        Debug_Log(DR_STR(g_chatEggPositiveStr,
                                         "Hey man, thanks for keeping me positive ;) - Shlime"));
                        break;
                    case 0x25c1bd9c:
                    case 0x5bef7213:
                    case 0x79b68915:
                    case 0xe02ae50c:
                    case 0xfd3bfb68:
                        Debug_Log(DR_STR(g_chatEggBabyComeBackStr,
                                         "Baby come back - Auran"));
                        break;
                    case 0x330a4a84:
                        Debug_Log(DR_STR(g_chatEggBinsFullStr,
                                         "My bin's full ya pimp - Shlime"));
                        break;
                    case 0x426db3b5:
                        Debug_Log(DR_STR(g_chatEggSoLongFishStr,
                                         "So long and thanks for all the fish! S,S,N,A,M"));
                        break;
                    case 0x5484085c:
                        Debug_Log(DR_STR(g_chatEggMelbourneBoyStr,
                                         "Get a life Melbourne boy, come to CA! - Shlime"));
                        break;
                    case 0x7b970c60:
                        Debug_Log(DR_STR(g_chatEggStarGruntStr,
                                         "This is an add for StarGruntRusher(TM) - StyxLord"));
                        break;
                    case 0x93ac1d96:
                        Debug_Log(DR_STR(g_chatEggJungleStr,
                                         "Welcome to the Jungle - S,S,N,A,M"));
                        break;
                    case 0xca8e42e6:
                        Debug_Log(DR_STR(g_chatEggHeadlinesStr,
                                         "Thanks for keeping us in the headlines"));
                        break;
                    case 0xce7166c5:
                        Debug_Log(DR_STR(g_chatEggZwaggaBeastStr,
                                         "We have come to see the earthman fight the two-headed zwagga beast"));
                        break;
                    case 0xd54fd0dd:
                        Debug_Log(DR_STR(g_chatEggMagicShirtStr,
                                         "How much for the magic shirt - Nerfarius, Shlime, Mustman"));
                        break;
                    case 0xd7f73af1:
                        Debug_Log(DR_STR(g_chatEggFunLadStr,
                                         "It's been fun lad, see ya in the future! - Shlime"));
                        break;
                    case 0xdb7121cd:
                        Debug_Log(DR_STR(g_chatEggGwaaarfixStr,
                                         "You are just a gwaaarfix pwogwaama - Nef"));
                        break;
                    }
                    g_igiChatEggLen = 0;
                }
                Igidisp_CloseTextListBox();
                break;

            case 0xc7:
                Slist_Scroll(zones[3].listBox, 0, -50000);
                break;

            case 0xc8:
                Slist_Scroll(zones[3].listBox, 0, -Font_GetHeight(0));
                break;

            case 0xc9:
                Slist_Scroll(zones[3].listBox, 0, -(Font_GetHeight(0) << 4));
                break;

            case 0xcf:
                Slist_Scroll(zones[3].listBox, 0, 50000);
                break;

            case 0xd0:
                Slist_Scroll(zones[3].listBox, 0, Font_GetHeight(0));
                break;

            case 0xd1:
                Slist_Scroll(zones[3].listBox, 0, Font_GetHeight(0) << 4);
                break;

            default:
                if (g_igiChatEggLen < 259) {
                    g_igiChatEggBuf[g_igiChatEggLen] =
                        (char)toupper((unsigned char)g_igiEventKeyChar);
                    g_igiChatEggLen++;
                    g_igiChatEggBuf[g_igiChatEggLen] = '\0';
                }
                break;
            }
            break;

        case 0x200:
            if ((zones[3].rx - 20 < g_igiPollMouseX &&
                 zones[3].rx - 4 > g_igiPollMouseX &&
                 zones[3].ly + 4 < g_igiPollMouseY &&
                 zones[3].ly + 20 > g_igiPollMouseY) ||
                g_igiPollMouseX < zones[3].lx ||
                g_igiPollMouseX > zones[3].rx ||
                g_igiPollMouseY < zones[3].ly ||
                g_igiPollMouseY > zones[3].ry) {
                Igidisp_CloseTextListBox();
            }
            break;

        case 0x400:
            if (g_igiMapDragMode == 5) {
                Mouse_SetClipBounds(0, 0, 639, 479);
                g_igiMapDragMode = 0;
                if (g_igiDragActive) {
                    Mouse_SetPosition(g_igiDragAnchorX, g_igiDragAnchorY);
                    Mouse_ShowCursor();
                }
            }
            break;
        }
        break;

    case 3:
        g_igiChatEggLen = 0;
        break;
    }
}
}

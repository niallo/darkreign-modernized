#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE (Igievnt.c), RVA [0xb25b0, 0xb278c) (476 bytes).
// Target symbol: @IgiEvnt_HandleEditBoxEvent@4.
// Compiler profile: vc42-squad.

#include <stddef.h>
#include <string.h>
#include "retail_strings.h"

#include "igizone.h"

extern "C" {
extern int g_igiCapturedZone;           // .data RVA 0x343cf8 (_g_igiCapturedZone)
extern int g_igiInputEventType;         // .data RVA 0x346fc0 (_g_igiInputEventType)
extern unsigned char g_igiEventKeyChar; // .data RVA 0x346fc4 (_g_igiEventKeyChar)
extern int g_igiEventKeyCode;           // .data RVA 0x346fc8 (_g_igiEventKeyCode)
extern int igi_346fcc;                  // .data RVA 0x346fcc (_igi_346fcc)

// Unbound retail .data symbols (proposed bindings):
extern char g_igiEditBoxBackupBuf[];       // .data RVA 0x30e1e0
extern const char g_igiEvntEditAssertFile[]; // .data RVA 0x1f99e4 ("D:\\Dev\\Projects\\DarkReign\\Igievnt.c")
extern const char g_igiEvntEditLockCond[]; // .data RVA 0x1f99c8 ("igi_nfo.lockzone == ZD_NULL")

// Claimed/bound callees:
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall IgiZone_Invalidate(int zoneId);                                 // RVA 0x28e80
void __fastcall EditBox_Init(EditBox *editBox, int left, int y, int width,
    unsigned char align, char *text, unsigned short flags, int cursorPos,
    int minPos, int maxLen, int fontIndex);                                     // RVA 0x71100
int __fastcall EditBox_HandleKey(EditBox *editBox, int scanCode,
    unsigned char keyChar, int modifiers);                                      // RVA 0x711d0
void __fastcall Mouse_SetClipBounds(int minX, int minY, int maxX, int maxY);    // RVA 0x85f60
void __fastcall Mouse_ShowCursor(void);                                         // RVA 0x86d70
void __fastcall Mouse_HideCursor(void);                                         // RVA 0x86d90
}

extern "C" unsigned char __fastcall IgiEvnt_HandleEditBoxEvent(int zoneId)
{
    ZoneChatPayload *zone = &zones[zoneId].chat;

    IgiZone_Invalidate(zoneId);

    switch (g_igiInputEventType) {
    case 0x80:
        if (zone->editing) {
            int result = EditBox_HandleKey(
                &zone->editBox,
                g_igiEventKeyCode,
                g_igiEventKeyChar,
                igi_346fcc);
            if (result >= 1 && result <= 2) {
                g_igiCapturedZone = 0;
                zone->editing = 0;
                Mouse_ShowCursor();
                Mouse_SetClipBounds(0, 0, 639, 479);
                if (result == 2) {
                    strcpy(zone->text, g_igiEditBoxBackupBuf);
                    return 0;
                }
                if (strlen(zone->text) == 0) {
                    strcpy(zone->text, g_igiEditBoxBackupBuf);
                }
                return 1;
            }
        }
        break;

    case 0x200:
        if (!zone->editing) {
            if (g_igiCapturedZone != 0) {
                DR_ASSERT_FILE_AT(3821,
                    g_igiEvntEditAssertFile,
                    "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                    g_igiEvntEditLockCond,
                    "igi_nfo.lockzone == ZD_NULL");
            }
            g_igiCapturedZone = zoneId;
            zone->editing = 1;
            Mouse_HideCursor();
            Mouse_SetClipBounds(
                zones[zoneId].lx,
                zones[zoneId].ly,
                zones[zoneId].rx,
                zones[zoneId].ry);
            strcpy(g_igiEditBoxBackupBuf, zone->text);
            EditBox_Init(
                &zone->editBox,
                zone->textX,
                zone->textY,
                zone->textWidth,
                1,
                zone->text,
                zone->flags,
                strlen(zone->text),
                0,
                zone->maxLen,
                zone->fontIndex);
        }
        break;
    }

    return 0;
}

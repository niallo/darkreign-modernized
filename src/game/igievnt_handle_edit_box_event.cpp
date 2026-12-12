#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE (Igievnt.c), RVA [0xb25b0, 0xb278c) (476 bytes).
// Target symbol: @IgiEvnt_HandleEditBoxEvent@4.
// Compiler profile: vc42-squad.

#include <stddef.h>
#include <string.h>
#include "retail_strings.h"

struct EditBox {
    int left;                // +0x00
    int y;                   // +0x04
    int width;               // +0x08
    int textX;               // +0x0c
    unsigned char align;     // +0x10
    unsigned char pad11[11]; // +0x11..0x1b
    char *text;              // +0x1c
    unsigned short flags;    // +0x20
    unsigned short pad22;    // +0x22
    int maxLen;              // +0x24
    int cursorPos;           // +0x28
    int maxChars;            // +0x2c
    int length;              // +0x30
    int fontIndex;           // +0x34
};

// Scope-local view of the 116-byte Zone record at RVA 0x343dac (_zones).
struct IgiEditZoneRecord {
    int id;                            // +0x00
    int state;                         // +0x04
    int type;                          // +0x08
    unsigned short lx;                 // +0x0c (0x343db8)
    unsigned short ly;                 // +0x0e (0x343dba)
    unsigned short rx;                 // +0x10 (0x343dbc)
    unsigned short ry;                 // +0x12 (0x343dbe)
    unsigned short value;              // +0x14
    unsigned char dirty;               // +0x16
    unsigned char visible;             // +0x17
    unsigned long argument;            // +0x18
    IgiEditZoneRecord *nextActive;     // +0x1c
    IgiEditZoneRecord *previousActive; // +0x20
    unsigned short textX;              // +0x24
    unsigned short textY;              // +0x26
    unsigned short editWidth;          // +0x28
    unsigned char editActive;          // +0x2a
    unsigned char pad2b;               // +0x2b
    EditBox editBox;                   // +0x2c..+0x63
    char *text;                        // +0x64
    int maxLen;                        // +0x68
    unsigned short editFlags;          // +0x6c
    unsigned short pad6e;              // +0x6e
    int fontIndex;                     // +0x70
};

DR_I386_SIZE_CHECK(EditBoxSizeCheck, sizeof(EditBox) == 56);
DR_I386_SIZE_CHECK(ZoneStrideCheck, sizeof(IgiEditZoneRecord) == 116);
DR_I386_SIZE_CHECK(ZoneEditActiveCheck, offsetof(IgiEditZoneRecord, editActive) == 0x2a);
DR_I386_SIZE_CHECK(ZoneEditBoxCheck, offsetof(IgiEditZoneRecord, editBox) == 0x2c);
DR_I386_SIZE_CHECK(ZoneTextCheck, offsetof(IgiEditZoneRecord, text) == 0x64);
DR_I386_SIZE_CHECK(ZoneMaxLenCheck, offsetof(IgiEditZoneRecord, maxLen) == 0x68);
DR_I386_SIZE_CHECK(ZoneEditFlagsCheck, offsetof(IgiEditZoneRecord, editFlags) == 0x6c);
DR_I386_SIZE_CHECK(ZoneFontCheck, offsetof(IgiEditZoneRecord, fontIndex) == 0x70);

extern "C" {
// Bound retail globals:
extern IgiEditZoneRecord zones[98];     // .data RVA 0x343dac (_zones)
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
    IgiEditZoneRecord *zone = &zones[zoneId];

    IgiZone_Invalidate(zoneId);

    switch (g_igiInputEventType) {
    case 0x80:
        if (zone->editActive) {
            int result = EditBox_HandleKey(
                &zone->editBox,
                g_igiEventKeyCode,
                g_igiEventKeyChar,
                igi_346fcc);
            if (result >= 1 && result <= 2) {
                g_igiCapturedZone = 0;
                zone->editActive = 0;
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
        if (!zone->editActive) {
            if (g_igiCapturedZone != 0) {
                DR_ASSERT_FILE_AT(3821,
                    g_igiEvntEditAssertFile,
                    "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                    g_igiEvntEditLockCond,
                    "igi_nfo.lockzone == ZD_NULL");
            }
            g_igiCapturedZone = zoneId;
            zone->editActive = 1;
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
                zone->editWidth,
                1,
                zone->text,
                zone->editFlags,
                strlen(zone->text),
                0,
                zone->maxLen,
                zone->fontIndex);
        }
        break;
    }

    return 0;
}

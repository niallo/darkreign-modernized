#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE (Igievnt.c), RVA [0xb88f0, 0xb8c60) (880 bytes).
// Two chat edit-box (zone 1) event callbacks, selected by event code in ecx:
//   0xb88f0 (432 B): IgiEvnt_HandleChatBoxEvent  (events 0 and 2)
//   0xb8aa0 (448 B): IgiEvnt_HandleChatBoxEventEx (events 0, 2 and 3 = activate)
// Provisional names: provisional_sub_b88f0, provisional_sub_b8aa0.
// The statics at 0x343e44..0x343e90 are the tail of zones[1] (0x343dac + 0x74).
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
extern IgiEditZoneRecord zones[98];     // .data RVA 0x343dac (_zones)
extern int g_igiCapturedZone;           // .data RVA 0x343cf8
extern int g_igiInputEventType;         // .data RVA 0x346fc0
extern unsigned char g_igiEventKeyChar; // .data RVA 0x346fc4
extern int g_igiEventKeyCode;           // .data RVA 0x346fc8
extern int igi_346fcc;                  // .data RVA 0x346fcc (key modifiers)
extern int g_igiEventZone;              // .data RVA 0x346fd0
extern int g_igiChatSavedMfdMode;       // .data RVA 0x3474a4

// Unbound retail .data (proposed bindings):
extern const char g_igiChatEditInitChar[];  // .data RVA 0x1f9d58 (empty string, first byte stored to text[0]) event 2
extern const char g_igiChatEditInitChar2[]; // .data RVA 0x1f9dd8 (empty string) event 3
extern const char retail_source_path_001f9d34[]; // .data RVA 0x1f9d34
extern const char g_igiChatLockCond1[];   // .data RVA 0x1f9d18
extern const char g_igiChatActiveCond[];  // .data RVA 0x1f9d5c ("z->text.active == FALSE")
extern const char retail_source_path_001f9d74[]; // .data RVA 0x1f9d74
extern const char g_igiChatLockCond2[];   // .data RVA 0x1f9d98
extern const char retail_source_path_001f9db4[]; // .data RVA 0x1f9db4

void __fastcall Game_Assert(int line, const char *file, const char *condition); // 0x28740
void __fastcall IgiZone_Invalidate(int zoneId);                                 // 0x28e80
void __fastcall Igidisp_DrawZone(int zoneId);                                   // 0x2cb50
void __fastcall IgiZone_DispatchEvent(int zoneId, int state);                   // 0x66960
void __fastcall IgiZone_SetStatus(int zoneId, int enabled);                     // 0x66ad0
void __fastcall EditBox_Init(EditBox *editBox, int left, int y, int width,
    unsigned char align, char *text, unsigned short flags, int cursorPos,
    int minPos, int maxLen, int fontIndex);                                     // 0x71100
int __fastcall EditBox_HandleKey(EditBox *editBox, int scanCode,
    unsigned char keyChar, int modifiers);                                      // 0x711d0
void __fastcall IgiEvnt_SetMfdMode(int mode);                                   // 0xae2f0
void __fastcall IgiEvent_SendChatMessage(char *message);                        // 0xb4360
int __fastcall NetSession_IsActive(void);                                       // 0x18d400
}

extern "C" void __fastcall IgiEvnt_HandleChatBoxEvent(int event)
{
    IgiEditZoneRecord *z = &zones[1];
    switch (event) {
    case 0:
        IgiZone_Invalidate(1);
        Igidisp_DrawZone(1);
        break;
    case 2:
        if (g_igiCapturedZone == 1 && g_igiInputEventType != 0x80) {
            if (g_igiEventZone == 0x45 || (g_igiEventZone >= 0x4a && g_igiEventZone <= 0x4e))
                IgiZone_DispatchEvent(g_igiEventZone, 2);
            else
                return;
        }
        switch (g_igiInputEventType) {
        case 0x80: {
            if (!z->editActive) return;
            int result = EditBox_HandleKey(&z->editBox, g_igiEventKeyCode, g_igiEventKeyChar, igi_346fcc);
            if (result == 2 || result == 1) {
                g_igiCapturedZone = 0;
                z->editActive = 0;
                IgiZone_SetStatus(1, 0);
                if (g_igiChatSavedMfdMode != 4)
                    IgiEvnt_SetMfdMode(g_igiChatSavedMfdMode);
            }
            if (NetSession_IsActive() && result == 1)
                IgiEvent_SendChatMessage(z->text);
            break;
        }
        case 0x200:
            if (z->editActive) return;
            if (g_igiCapturedZone != 0)
                DR_ASSERT_FILE_AT(7758, retail_source_path_001f9d34,
                    "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                    g_igiChatLockCond1, "igi_nfo.lockzone == ZD_NULL");
            g_igiCapturedZone = 1;
            z->editActive = 1;
            z->text[0] = g_igiChatEditInitChar[0];
            EditBox_Init(&z->editBox, z->textX, z->textY, z->editWidth, 1, z->text,
                z->editFlags, strlen(z->text), 0, z->maxLen, z->fontIndex);
            break;
        }
        break;
    }
}

extern "C" void __fastcall IgiEvnt_HandleChatBoxEventEx(int event)
{
    IgiEditZoneRecord *z = &zones[1];
    switch (event) {
    case 0:
        IgiZone_Invalidate(1);
        Igidisp_DrawZone(1);
        break;
    case 2:
        if (g_igiCapturedZone == 1 && g_igiInputEventType != 0x80) {
            if (g_igiEventZone == 0x45 || (g_igiEventZone >= 0x4a && g_igiEventZone <= 0x4e))
                IgiZone_DispatchEvent(g_igiEventZone, 2);
            else
                return;
        }
        if (g_igiInputEventType == 0x80) {
            if (!z->editActive) return;
            int result = EditBox_HandleKey(&z->editBox, g_igiEventKeyCode, g_igiEventKeyChar, igi_346fcc);
            if (result == 2 || result == 1) {
                g_igiCapturedZone = 0;
                z->editActive = 0;
                IgiZone_SetStatus(1, 0);
                if (g_igiChatSavedMfdMode != 4)
                    IgiEvnt_SetMfdMode(g_igiChatSavedMfdMode);
            }
            if (NetSession_IsActive() && result == 1)
                IgiEvent_SendChatMessage(z->text);
        }
        break;
    case 3:
        if (z->editActive)
            DR_ASSERT_FILE_AT(7830, retail_source_path_001f9d74,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiChatActiveCond, "z->text.active == FALSE");
        if (g_igiCapturedZone != 0)
            DR_ASSERT_FILE_AT(7831, retail_source_path_001f9db4,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiChatLockCond2, "igi_nfo.lockzone == ZD_NULL");
        g_igiCapturedZone = 1;
        z->editActive = 1;
        z->text[0] = g_igiChatEditInitChar2[0];
        EditBox_Init(&z->editBox, z->textX, z->textY, z->editWidth, 1, z->text,
            z->editFlags, strlen(z->text), 0, z->maxLen, z->fontIndex);
        break;
    }
}

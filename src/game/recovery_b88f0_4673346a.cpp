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

#include "igizone.h"

extern "C" {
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
    ZoneChatPayload *z = &zones[1].chat;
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
            if (!z->editing) return;
            int result = EditBox_HandleKey(&z->editBox, g_igiEventKeyCode, g_igiEventKeyChar, igi_346fcc);
            if (result == 2 || result == 1) {
                g_igiCapturedZone = 0;
                z->editing = 0;
                IgiZone_SetStatus(1, 0);
                if (g_igiChatSavedMfdMode != 4)
                    IgiEvnt_SetMfdMode(g_igiChatSavedMfdMode);
            }
            if (NetSession_IsActive() && result == 1)
                IgiEvent_SendChatMessage(z->text);
            break;
        }
        case 0x200:
            if (z->editing) return;
            if (g_igiCapturedZone != 0)
                DR_ASSERT_FILE_AT(7758, retail_source_path_001f9d34,
                    "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                    g_igiChatLockCond1, "igi_nfo.lockzone == ZD_NULL");
            g_igiCapturedZone = 1;
            z->editing = 1;
            z->text[0] = g_igiChatEditInitChar[0];
            EditBox_Init(&z->editBox, z->textX, z->textY, z->textWidth, 1, z->text,
                z->flags, strlen(z->text), 0, z->maxLen, z->fontIndex);
            break;
        }
        break;
    }
}

extern "C" void __fastcall IgiEvnt_HandleChatBoxEventEx(int event)
{
    ZoneChatPayload *z = &zones[1].chat;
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
            if (!z->editing) return;
            int result = EditBox_HandleKey(&z->editBox, g_igiEventKeyCode, g_igiEventKeyChar, igi_346fcc);
            if (result == 2 || result == 1) {
                g_igiCapturedZone = 0;
                z->editing = 0;
                IgiZone_SetStatus(1, 0);
                if (g_igiChatSavedMfdMode != 4)
                    IgiEvnt_SetMfdMode(g_igiChatSavedMfdMode);
            }
            if (NetSession_IsActive() && result == 1)
                IgiEvent_SendChatMessage(z->text);
        }
        break;
    case 3:
        if (z->editing)
            DR_ASSERT_FILE_AT(7830, retail_source_path_001f9d74,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiChatActiveCond, "z->text.active == FALSE");
        if (g_igiCapturedZone != 0)
            DR_ASSERT_FILE_AT(7831, retail_source_path_001f9db4,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiChatLockCond2, "igi_nfo.lockzone == ZD_NULL");
        g_igiCapturedZone = 1;
        z->editing = 1;
        z->text[0] = g_igiChatEditInitChar2[0];
        EditBox_Init(&z->editBox, z->textX, z->textY, z->textWidth, 1, z->text,
            z->flags, strlen(z->text), 0, z->maxLen, z->fontIndex);
        break;
    }
}

// Clean-room reconstruction of DKREIGN.EXE RVA [0xacf10, 0xad120) (528 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (inlined popup helpers at lines 1000, 1012).
// 0xacf10 (272B) was provisional_sub_acf10 -> Igievnt_ShowDialog
// 0xad020 (256B) was provisional_sub_ad020 -> Igievnt_ShowPrompt

#include "igizone.h"
#include "retail_strings.h"

enum {
    IGI_ZONE_DIALOG_POPUP = 0xe,   // zones[14].type at RVA 0x34440c
    IGI_ZONE_PROMPT_POPUP = 0x11,  // zones[17].type at RVA 0x344568
    ZT_POPUP = 3
};

typedef void (__fastcall *IgiDialogConfirmCallback)(void);

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);              // RVA 0x28740
void __fastcall IgiZone_SetStatus(int zd, int status);                                       // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                                          // RVA 0x66b80
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity); // RVA 0xaafa0

extern int g_igiMapDragMode;                                                                 // RVA 0x343ce8
extern int g_igiListDragMode;                                                                // RVA 0x343cec
extern char g_igiDialogPrimaryText[255];                                                     // RVA 0x34760c
extern char g_igiDialogSecondaryText[255];                                                   // RVA 0x34770b
extern IgiDialogConfirmCallback g_igiDialogConfirmCallback;                                  // RVA 0x34780c
extern char g_igiPromptPrimaryText[255];                                                     // RVA 0x347810
extern IgiDialogConfirmCallback g_igiConfirmDialogCallback;                                  // RVA 0x347910
extern char g_igiPopupSetPendingCond[];                                                      // RVA 0x1f8a88
extern char g_igiPopupSetPendingFile[];                                                      // RVA 0x1f8ab0
extern char g_igiPopupToggleCond[];                                                          // RVA 0x1f8b10
extern char g_igiPopupToggleFile[];                                                          // RVA 0x1f8b38
extern char g_igiDialogEmptyPrimary[];                                                       // RVA 0x1f8b5c
extern char g_igiDialogEmptySecondary[];                                                     // RVA 0x1f8b60
extern char g_igiEvntEmptyString[];                                                          // RVA 0x1f8b64
}

static inline void IgiPopup_SetPending(int zd, int pending)
{
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_AT(1000, g_igiPopupSetPendingFile, g_igiPopupSetPendingCond,
                     "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }
    zones[zd].popupValue = pending;
}

static inline unsigned char IgiPopup_Toggle(int zd)
{
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_AT(1012, g_igiPopupToggleFile, g_igiPopupToggleCond,
                     "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }

    if (provisional_Igizone_066b80(zd)) {
        IgiZone_SetStatus(zd, 0);
    } else if (!g_igiMapDragMode && !g_igiListDragMode) {
        IgiPopup_SetPending(zd, 0);
        IgiZone_SetStatus(zd, 1);
    } else {
        IgiPopup_SetPending(zd, 1);
    }

    return provisional_Igizone_066b80(zd);
}

// RVA 0xacf10: ecx = callback, edx = primary text, stack = secondary text (callee pops 4).
extern "C" void __fastcall Igievnt_ShowDialog(
    IgiDialogConfirmCallback confirmCallback,
    const char *primaryText,
    const char *secondaryText)
{
    g_igiDialogConfirmCallback = confirmCallback;
    if (!primaryText) {
        primaryText = DR_STR(g_igiDialogEmptyPrimary, "");
    }
    String_CopyBounded(g_igiDialogPrimaryText, primaryText, 255);
    if (!secondaryText) {
        secondaryText = DR_STR(g_igiDialogEmptySecondary, "");
    }
    String_CopyBounded(g_igiDialogSecondaryText, secondaryText, 255);
    if (!provisional_Igizone_066b80(IGI_ZONE_DIALOG_POPUP)) {
        IgiPopup_Toggle(IGI_ZONE_DIALOG_POPUP);
    }
}

// RVA 0xad020: ecx = callback, edx = prompt text.
extern "C" unsigned char __fastcall Igievnt_ShowPrompt(
    IgiDialogConfirmCallback confirmCallback,
    const char *promptText)
{
    g_igiConfirmDialogCallback = confirmCallback;
    if (!promptText) {
        promptText = DR_STR(g_igiEvntEmptyString, "");
    }
    String_CopyBounded(g_igiPromptPrimaryText, promptText, 255);
    unsigned char status = provisional_Igizone_066b80(IGI_ZONE_PROMPT_POPUP);
    if (!status) {
        status = IgiPopup_Toggle(IGI_ZONE_PROMPT_POPUP);
    }
    return status;
}

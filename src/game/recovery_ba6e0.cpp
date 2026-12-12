// Clean-room reconstruction of DKREIGN.EXE RVA [0xba6e0, 0xba80e) (302 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (inlined popup helpers at lines 1000, 1012).
// Entry symbol: @IgiEvnt_OnRestartButton@4.

#include "igizone.h"
#include "retail_strings.h"

enum {
    IGI_ZONE_CONFIRM_POPUP = 0x11,
    IGI_ZONE_RESTART_BUTTON = 0x55,
    ZT_POPUP = 3
};

typedef void (__fastcall *IgiConfirmDialogCallback)(int confirmed);

extern "C" {
// Existing claimed / bound functions
void __fastcall Game_Assert(int line, const char *file, const char *condition);                  // RVA 0x28740
void __fastcall IgiZone_SetStatus(int zd, int status);                                           // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                                              // RVA 0x66b80
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);   // RVA 0xaafa0
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int allowRightClick);            // RVA 0xb2330
void __fastcall IgiEvnt_ConfirmQuitCallback(int confirmed);                                      // RVA 0xad410

// Existing bound globals
extern int g_igiMapDragMode;                                                                     // RVA 0x343ce8
extern int g_igiListDragMode;                                                                    // RVA 0x343cec
extern int g_igiQuitTargetMode;                                                                  // RVA 0x347600
extern int g_igiQuitReason;                                                                      // RVA 0x347604
extern char g_igiPromptPrimaryText[256];                                                         // RVA 0x347810
extern IgiConfirmDialogCallback g_igiConfirmDialogCallback;                                      // RVA 0x347910
extern char g_igiPopupSetPendingCond[];                                                          // RVA 0x1f8a88: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupSetPendingFile[];                                                          // RVA 0x1f8ab0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiPopupToggleCond[];                                                              // RVA 0x1f8b10: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupToggleFile[];                                                              // RVA 0x1f8b38: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiEvntEmptyString[];                                                              // RVA 0x1f8b64: ""
}

static inline void __fastcall IgiPopup_SetPending(int zd, int pending)
{
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_AT(1000, g_igiPopupSetPendingFile, g_igiPopupSetPendingCond,
                     "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }
    zones[zd].popupValue = pending;
}

static inline unsigned char __fastcall IgiPopup_Toggle(int zd)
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

static inline void __cdecl IgiConfirmDialog_Show(
    const char *promptText,
    IgiConfirmDialogCallback confirmCallback)
{
    g_igiConfirmDialogCallback = confirmCallback;
    String_CopyBounded(
        g_igiPromptPrimaryText,
        promptText ? promptText : DR_STR(g_igiEvntEmptyString, ""),
        255);
    if (!provisional_Igizone_066b80(IGI_ZONE_CONFIRM_POPUP)) {
        IgiPopup_Toggle(IGI_ZONE_CONFIRM_POPUP);
    }
}

extern "C" void __fastcall IgiEvnt_OnRestartButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(IGI_ZONE_RESTART_BUTTON, event, 0) == 1) {
        g_igiQuitTargetMode = 2;
        g_igiQuitReason = 0;
        IgiConfirmDialog_Show(
            zones[IGI_ZONE_RESTART_BUTTON].button.name,
            IgiEvnt_ConfirmQuitCallback);
    }
}

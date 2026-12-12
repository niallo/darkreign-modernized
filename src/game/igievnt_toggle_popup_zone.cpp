// Clean-room reconstruction of DKREIGN.EXE RVA [0xad260, 0xad375) (277 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (inlined popup helpers at lines 1000, 1012).
// Entry symbol: @Igievnt_TogglePopupZone@0 (queue provisional symbol: provisional_sub_ad260).

#include "igizone.h"
#include "retail_strings.h"

enum {
    IGI_ZONE_DIALOG_POPUP = 0xe,
    ZT_POPUP = 3
};

typedef void (__fastcall *IgiDialogConfirmCallback)(void);

extern "C" {
// Existing claimed / bound functions
void __fastcall Game_Assert(int line, const char *file, const char *condition);          // RVA 0x28740
void __fastcall IgiZone_SetStatus(int zd, int status);                                   // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                                      // RVA 0x66b80
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity); // RVA 0xaafa0

// Proposed binding: dialog confirmation callback that clears g_runMode (RVA 0x34e60c)
void __fastcall Igievnt_EndRunModeCallback(void);                                        // RVA 0xad120

// Existing bound globals
extern int g_igiMapDragMode;                                                             // RVA 0x343ce8
extern int g_igiListDragMode;                                                            // RVA 0x343cec
extern char g_igiDialogPrimaryText[255];                                                 // RVA 0x34760c
extern char g_igiDialogSecondaryText[255];                                               // RVA 0x34770b
extern char g_igiPopupSetPendingCond[];                                                  // RVA 0x1f8a88: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupSetPendingFile[];                                                  // RVA 0x1f8ab0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiPopupToggleCond[];                                                      // RVA 0x1f8b10: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupToggleFile[];                                                      // RVA 0x1f8b38: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"

// Proposed bindings / semantic aliases (pending binding review)
extern const char *g_igiEndDialogPrimaryText;                                            // RVA 0x343cc8
extern const char *g_igiEndDialogSecondaryText;                                          // RVA 0x343ccc
extern IgiDialogConfirmCallback g_igiDialogConfirmCallback;                              // RVA 0x34780c (alias for _igi_34780c)
extern char g_igiDialogEmptyPrimary[];                                                   // RVA 0x1f8b5c: "" (alias for _s_1f8b5c)
extern char g_igiDialogEmptySecondary[];                                                 // RVA 0x1f8b60: "" (alias for _s_1f8b60)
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

static inline void __fastcall IgiDialog_Show(
    const char *primaryText,
    const char *secondaryText,
    IgiDialogConfirmCallback confirmCallback)
{
    g_igiDialogConfirmCallback = confirmCallback;
    String_CopyBounded(
        g_igiDialogPrimaryText,
        primaryText ? primaryText : DR_STR(g_igiDialogEmptyPrimary, ""),
        255);
    if (!secondaryText) {
        secondaryText = DR_STR(g_igiDialogEmptySecondary, "");
    }
    String_CopyBounded(
        g_igiDialogSecondaryText,
        secondaryText,
        255);
    if (!provisional_Igizone_066b80(IGI_ZONE_DIALOG_POPUP)) {
        IgiPopup_Toggle(IGI_ZONE_DIALOG_POPUP);
    }
}

extern "C" void __fastcall Igievnt_TogglePopupZone(void)
{
    IgiDialog_Show(
        g_igiEndDialogPrimaryText,
        g_igiEndDialogSecondaryText,
        Igievnt_EndRunModeCallback);
}

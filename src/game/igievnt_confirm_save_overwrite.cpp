// Clean-room reconstruction of DKREIGN.EXE RVA [0xb9ac0, 0xb9cb7) (503 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (inlined popup helpers at lines 1000, 1012).
// Entry symbol: @Igievnt_ConfirmSaveOverwrite@4 (queue/legacy binding: @f_b9ac0@4).

#include "igizone.h"
#include "retail_strings.h"

enum {
    IGI_ZONE_SAVE_POPUP = 0xc,
    IGI_ZONE_DIALOG_POPUP = 0xe,
    ZT_POPUP = 3
};

typedef void (__fastcall *IgiDialogConfirmCallback)(void);

extern "C" {
// Existing claimed / bound functions
void __fastcall Game_Assert(int line, const char *file, const char *condition);              // RVA 0x28740
void __fastcall Gamemsg_Play(void *message);                                                 // RVA 0x63940
void __fastcall IgiZone_SetStatus(int zd, int status);                                       // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                                          // RVA 0x66b80
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity); // RVA 0xaafa0

// Proposed semantic alias for existing placeholder claim/binding at RVA 0x8f6b0 (@f_8f6b0@8 / @provisional_Save_c_routine_at_0x8f6b0@8)
int __fastcall provisional_Save_c_routine_at_0x8f6b0(const char *path, int flags);                                  // RVA 0x8f6b0

// Existing bound globals
extern void *g_igiQuickSaveConfirmSound;                                                     // RVA 0x318358
extern int g_igiMapDragMode;                                                                 // RVA 0x343ce8
extern int g_igiListDragMode;                                                                // RVA 0x343cec
extern char g_igiDialogPrimaryText[255];                                                     // RVA 0x34760c
extern char g_igiDialogSecondaryText[255];                                                   // RVA 0x34770b
extern IgiDialogConfirmCallback g_igiDialogConfirmCallback;                                  // RVA 0x34780c
extern char g_igiPopupSetPendingCond[];                                                      // RVA 0x1f8a88: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupSetPendingFile[];                                                      // RVA 0x1f8ab0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiPopupToggleCond[];                                                          // RVA 0x1f8b10: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupToggleFile[];                                                          // RVA 0x1f8b38: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiDialogEmptyPrimary[];                                                       // RVA 0x1f8b5c: ""
extern char g_igiDialogEmptySecondary[];                                                     // RVA 0x1f8b60: ""

// Proposed semantic aliases for existing placeholder bindings
extern char p_30e4f8[];                                                             // RVA 0x30e4f8 (legacy: _p_30e4f8)
extern const char *p_343cd4;                                                       // RVA 0x343cd4 (legacy: _p_343cd4)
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
    if (!primaryText) {
        primaryText = DR_STR(g_igiDialogEmptyPrimary, "");
    }
    String_CopyBounded(
        g_igiDialogPrimaryText,
        primaryText,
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

extern "C" void __fastcall Igievnt_ConfirmSaveOverwrite(int confirmed)
{
    if (!confirmed) {
        return;
    }

    if (!provisional_Save_c_routine_at_0x8f6b0(p_30e4f8, 0)) {
        IgiDialog_Show(p_343cd4, 0, 0);
    } else {
        Gamemsg_Play(g_igiQuickSaveConfirmSound);
    }

    IgiPopup_Toggle(IGI_ZONE_SAVE_POPUP);
}

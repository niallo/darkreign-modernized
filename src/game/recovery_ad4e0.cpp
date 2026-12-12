// GOG 2.1.0.46 DKREIGN.EXE RVA 0xad4e0..0xad5e1.
// Queue provenance: provisional_sub_ad4e0. Igievnt.c popup helpers.
#include "igizone.h"
#include "retail_strings.h"
enum { ZT_POPUP = 3 };
typedef void (__fastcall *IgiConfirmDialogCallback)(int confirmed);
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall IgiZone_SetStatus(int zd, int status);
unsigned char __fastcall provisional_Igizone_066b80(int zd);
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
void __fastcall IgiEvnt_ConfirmQuitCallback(int confirmed);
extern int g_igiMapDragMode, g_igiListDragMode;
extern int g_igiQuitTargetMode, g_igiQuitReason;
extern char g_igiPromptPrimaryText[255];
extern IgiConfirmDialogCallback g_igiConfirmDialogCallback;
extern char g_igiEvntEmptyString[];
extern char g_igiPopupSetPendingCond[], g_igiPopupSetPendingFile[];
extern char g_igiPopupToggleCond[], g_igiPopupToggleFile[];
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

extern "C" void __fastcall IgiEvnt_RequestQuit(int targetMode, int reason, const char *promptText)
{
    g_igiQuitTargetMode = targetMode;
    g_igiQuitReason = reason;
    g_igiConfirmDialogCallback = IgiEvnt_ConfirmQuitCallback;
    String_CopyBounded(g_igiPromptPrimaryText,
        promptText ? promptText : DR_STR(g_igiEvntEmptyString, ""), 255);
    if (!provisional_Igizone_066b80(17)) {
        IgiPopup_Toggle(17);
    }
}

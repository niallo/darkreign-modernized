// Clean-room reconstruction of DKREIGN.EXE RVA [0xb4f70, 0xb5052) (226 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (inlined popup helpers at lines 1000, 1012).
// Entry symbol: @IgiEvnt_OnSideDoItButton@4.

#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "retail_strings.h"

enum {
    IGI_ZONE_SIDE_DO_IT_BUTTON = 0x15,
    IGI_ZONE_SIDE_DO_IT_POPUP = 0x16,
    ZT_POPUP = 3
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);  // RVA 0x28740
void __fastcall IgiZone_Invalidate(int zd);                                      // RVA 0x28e80
void __fastcall IgiZone_SetStatus(int zd, int status);                           // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                              // RVA 0x66b80
void __fastcall Net_DisconnectAndShutdown(void);                                 // RVA 0x1941f0

extern int g_igiMapDragMode;                                                     // RVA 0x343ce8
extern int g_igiListDragMode;                                                    // RVA 0x343cec
extern char g_igiPopupSetPendingCond[];                                          // RVA 0x1f8a88: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupSetPendingFile[];                                          // RVA 0x1f8ab0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiPopupToggleCond[];                                              // RVA 0x1f8b10: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupToggleFile[];                                              // RVA 0x1f8b38: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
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

extern "C" void __fastcall IgiEvnt_OnSideDoItButton(int event)
{
    IgiZone_Invalidate(IGI_ZONE_SIDE_DO_IT_BUTTON);
    if (IgiEvnt_HandleButtonEvent(IGI_ZONE_SIDE_DO_IT_BUTTON, event, 0) == 1) {
        Net_DisconnectAndShutdown();
        IgiPopup_Toggle(IGI_ZONE_SIDE_DO_IT_POPUP);
    }
}

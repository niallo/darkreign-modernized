// Clean-room reconstruction of DKREIGN.EXE RVA [0xb4d60, 0xb4e42) (226 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (inlined popup helpers at lines 1000, 1012).
// Entry symbol: @IgiEvnt_OnKickDoItButton@4

#include "igizone.h"
#include "retail_strings.h"

enum {
    IGI_ZONE_KICK_DOIT_BUTTON = 0x13,
    IGI_ZONE_KICK_POPUP = 0x14,
    ZT_POPUP = 3
};

extern "C" {
// Existing claimed / bound functions
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall IgiZone_SetStatus(int zd, int status);                          // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                             // RVA 0x66b80
int __fastcall IgiEvnt_HandleButtonEvent(int zd, int event, int arg);           // RVA 0xb2330

// Proposed semantic alias for existing placeholder claim @provisional_sub_193ee0@0 (Net_round.c)
void __fastcall NetRound_DropNodes(void);                                       // RVA 0x193ee0

// Existing bound globals
extern int g_igiMapDragMode;                                                    // RVA 0x343ce8
extern int g_igiListDragMode;                                                   // RVA 0x343cec
extern char g_igiPopupSetPendingCond[];                                         // RVA 0x1f8a88: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupSetPendingFile[];                                         // RVA 0x1f8ab0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiPopupToggleCond[];                                             // RVA 0x1f8b10: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupToggleFile[];                                             // RVA 0x1f8b38: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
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

extern "C" void __fastcall IgiEvnt_OnKickDoItButton(int event)
{
    IgiZone_Invalidate(IGI_ZONE_KICK_DOIT_BUTTON);
    if (IgiEvnt_HandleButtonEvent(IGI_ZONE_KICK_DOIT_BUTTON, event, 0) == 1) {
        NetRound_DropNodes();
        IgiPopup_Toggle(IGI_ZONE_KICK_POPUP);
    }
}

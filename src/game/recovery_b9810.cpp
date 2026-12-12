// Clean-room reconstruction of DKREIGN.EXE RVA [0xb9810, 0xb996b) (347 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (inlined popup helpers at lines 987, 1000, 1012).
// Entry symbol: @IgiEvnt_OnSavePopupZone@4
// Compiler profile: vc42-squad

#include "igizone.h"
#include "retail_strings.h"

enum {
    IGI_ZONE_SAVE_LIST = 0x9,
    IGI_ZONE_SAVE_POPUP = 0xc,
    ZT_POPUP = 3
};

struct Slist {
    unsigned char unknown00[0x38];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_56_0[4];
#endif
    int scrollY;
};

extern "C" {
// Existing claimed / bound functions
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall Slist_Clear(Slist *list);                                       // RVA 0x34f60
void __fastcall provisional_Slist_c_routine_at_0x34fe0(Slist *list, const char *directory);    // RVA 0x34fe0
int __fastcall Slist_Scroll(Slist *list, int dx, int dy);                       // RVA 0x35510
void __fastcall IgiZone_SetStatus(int zd, int status);                          // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                             // RVA 0x66b80

// Existing bound globals
extern int g_igiMapDragMode;                 // RVA 0x343ce8
extern int g_igiListDragMode;                // RVA 0x343cec
Slist *g_igiSaveListBox = {};              // RVA 0x3474fc
extern char g_saveDirectory[];               // RVA 0x34e300
extern int g_runMode;                        // RVA 0x34e60c
extern char g_igiPopupSetPendingCond[];      // RVA 0x1f8a88: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupSetPendingFile[];      // RVA 0x1f8ab0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiPopupToggleCond[];          // RVA 0x1f8b10: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupToggleFile[];          // RVA 0x1f8b38: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"

// Proposed bindings for line-987 popup assert strings
extern char g_igiPopupIsPendingCond[];       // RVA 0x1f8a00: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupIsPendingFile[];       // RVA 0x1f8a28: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
}

static inline int __fastcall IgiPopup_IsPending(int zd)
{
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_AT(987, g_igiPopupIsPendingFile, g_igiPopupIsPendingCond,
                     "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }
    return zones[zd].popupValue;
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

extern "C" void __fastcall IgiEvnt_OnSavePopupZone(int event)
{
    switch (event) {
    case 0:
        IgiZone_Invalidate(IGI_ZONE_SAVE_POPUP);
        Igidisp_DrawZone(IGI_ZONE_SAVE_POPUP);
        break;
    case 3: {
        g_runMode = 4;
        int savedScrollY = g_igiSaveListBox->scrollY;
        Slist_Clear(g_igiSaveListBox);
        provisional_Slist_c_routine_at_0x34fe0(g_igiSaveListBox, g_saveDirectory);
        Slist_Scroll(g_igiSaveListBox, 0, savedScrollY);
        IgiZone_Invalidate(IGI_ZONE_SAVE_LIST);
        break;
    }
    case 4:
        g_runMode = 3;
        break;
    case 5:
        if (IgiPopup_IsPending(IGI_ZONE_SAVE_POPUP)) {
            IgiPopup_Toggle(IGI_ZONE_SAVE_POPUP);
        }
        break;
    }
}

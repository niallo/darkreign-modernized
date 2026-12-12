// Clean-room reconstruction of DKREIGN.EXE RVA [0xacde0, 0xacf09) (297 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (lines 1011-1012; inlined
// popup pending helper at lines 999-1000).
// Queue symbol: @IgiEvnt_OpenZoneModal@4

#include "igizone.h"
#include "retail_strings.h"

enum {
    ZD_MAXIMUM = 98,
    ZT_POPUP = 3
};

extern "C" {
// Existing bound / claimed functions
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall IgiZone_SetStatus(int zd, int status);                          // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                             // RVA 0x66b80

// Existing bound globals (zones[] at RVA 0x343dac is declared in igizone.h)
extern int g_igiMapDragMode;                                                    // RVA 0x343ce8
extern int g_igiListDragMode;                                                   // RVA 0x343cec

// Existing bound .data assertion strings
extern char g_igiPopupSetPendingCond[];                                         // RVA 0x1f8a88: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupSetPendingFile[];                                         // RVA 0x1f8ab0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char g_igiPopupToggleCond[];                                             // RVA 0x1f8b10: "igi_nfo.zone.data[zd].type == ZT_POPUP"
extern char g_igiPopupToggleFile[];                                             // RVA 0x1f8b38: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"

// Proposed semantic bindings for .data assertion strings
extern char g_igiPopupSetPendingRangeCond[];                                    // RVA 0x1f8a4c: "zd>=0 && zd<ZD_MAXIMUM"
extern char g_igiPopupSetPendingRangeFile[];                                    // RVA 0x1f8a64: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" (retail_source_path_001f8a64)
extern char g_igiPopupToggleRangeCond[];                                        // RVA 0x1f8ad4: "zd>=0 && zd<ZD_MAXIMUM"
extern char g_igiPopupToggleRangeFile[];                                        // RVA 0x1f8aec: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" (retail_source_path_001f8aec)
}

static inline void __fastcall IgiPopup_SetPending(int zd, int pending)
{
    if (zd < 0 || zd >= ZD_MAXIMUM) {
        DR_ASSERT_FILE_AT(999,
                          g_igiPopupSetPendingRangeFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                          g_igiPopupSetPendingRangeCond, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_FILE_AT(1000,
                          g_igiPopupSetPendingFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                          g_igiPopupSetPendingCond, "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }
    zones[zd].popupValue = pending;
}

extern "C" int __fastcall IgiEvnt_OpenZoneModal(int zd)
{
    if (zd < 0 || zd >= ZD_MAXIMUM) {
        DR_ASSERT_FILE_AT(1011,
                          g_igiPopupToggleRangeFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                          g_igiPopupToggleRangeCond, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_FILE_AT(1012,
                          g_igiPopupToggleFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                          g_igiPopupToggleCond, "igi_nfo.zone.data[zd].type == ZT_POPUP");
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

// Clean-room reconstruction of DKREIGN.EXE RVA [0xae2f0, 0xae6fc) (1036 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (line 1657, with inlined
// IgiPopup_Toggle at line 1012, ReleaseStdButton at line 1479, and
// PressStdButton at lines 1462-1463).
// Bound symbol: @IgiEvnt_SetMfdMode@4 (legacy alias @f_ae2f0@4).

#include "igizone.h"
#include "retail_strings.h"

enum {
    ZT_STDBTN = 0,
    ZT_POPUP = 3,
    ZD_MAXIMUM = 98,
    IGI_ZONE_POPUP_MENU = 0x0c,
    IGI_ZONE_MFD_BUILD_BTN = 0x1e,
    IGI_ZONE_MFD_ORDERS_BTN = 0x1f,
    IGI_ZONE_MFD_TRAILS_BTN = 0x20,
    IGI_ZONE_MFD_COMMS_BTN = 0x21,
    IGI_ZONE_MFD_SPECIAL_BTN = 0x22,
    IGI_ZONE_MFD_OPTIONS_BTN = 0x23,
    IGI_ZONE_BUILD_UPGRADE_BTN = 0x2a,
    IGI_ZONE_BUILD_DECONSTRUCT_BTN = 0x2b,
    IGI_ZONE_BUILD_LIST = 0x2c
};

extern "C" {
// Claimed / bound functions
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall IgiDisp_MarkPanelsDirty(void);                                  // RVA 0x287e0
void __fastcall IgiZone_DispatchEvent(int zd, int eventId);                     // RVA 0x66960
void __fastcall IgiZone_SetStatus(int zd, int status);                          // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                             // RVA 0x66b80
void __fastcall provisional_Igizone_66c80(unsigned long mask);                  // RVA 0x66c80
void __cdecl Game_Error(int category, const char *format, ...);                 // RVA 0x809b0
void __fastcall IgiBuild_RefreshUnitList(void);                                 // RVA 0xac7b0
void __fastcall IgiBuild_RefreshBuildingList(void);                             // RVA 0xac860
void __fastcall IgiBuild_RefreshInfiltratedUnitList(void);                      // RVA 0xac920
void __fastcall IgiBuild_RefreshInfiltratedBuildingList(void);                  // RVA 0xaca30
void __fastcall IgiPopup_SetPending(int zd, int pending);                       // RVA 0xacd80
void __fastcall IgiEvnt_SetMode(int newmode);                                   // RVA 0xade00
int __fastcall NetSession_IsActive(void);                                       // RVA 0x18d400

// Bound globals
extern const char *g_errorFile;                 // RVA 0x318ac4
extern int g_errorLine;                         // RVA 0x318ac8
extern int g_igiOrderMode;                    // RVA 0x343ce0
extern int g_igiMapDragMode;                    // RVA 0x343ce8
extern int g_igiListDragMode;                   // RVA 0x343cec
extern int g_igiActiveBuildTab;                 // RVA 0x347144
extern unsigned char g_igiOrdersTab;            // RVA 0x347168
extern unsigned char g_igiTrailsTab;            // RVA 0x347293
extern unsigned char igidisp_debugFlags_347914; // RVA 0x347914

// Externally bound retail strings
extern const char g_igiPopupToggleCond[];             // RVA 0x1f8b10
extern const char g_igiPopupToggleFile[];             // RVA 0x1f8b38
extern const char retail_source_path_001f8ff4[];      // RVA 0x1f8ff4 (proposed _-prefixed COFF alias)
extern const char g_igiEvntInvalidMfdModeFormat[];    // RVA 0x1f9018
extern const char g_igiAssertReleaseStdButtonType[];  // RVA 0x1f8ed8
extern const char retail_source_path_001f8f00[];      // RVA 0x1f8f00
extern const char g_igiBtnDownZoneRangeExpr[];        // RVA 0x1f8e14
extern const char retail_source_path_001f8e2c[];      // RVA 0x1f8e2c
extern const char g_igiAssertPressStdButtonType[];    // RVA 0x1f8e50
extern const char retail_source_path_001f8e78[];      // RVA 0x1f8e78
}

static inline unsigned char IgiPopup_ToggleInline(int zd)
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

static inline void IgiEvnt_ReleaseStdButtonInline(int zd)
{
    if (zones[zd].type != ZT_STDBTN) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00,
                     g_igiAssertReleaseStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }

    if (zones[zd].button.state != 0) {
        zones[zd].button.state = 0;
        IgiZone_Invalidate(zd);
    }
}

static inline void IgiEvnt_PressStdButtonInline(int zd)
{
    if (zd < 0 || zd >= ZD_MAXIMUM) {
        DR_ASSERT_AT(1462, retail_source_path_001f8e2c,
                     g_igiBtnDownZoneRangeExpr,
                     "zd>=0 && zd<ZD_MAXIMUM");
    }

    if (zones[zd].type != ZT_STDBTN) {
        DR_ASSERT_AT(1463, retail_source_path_001f8e78,
                     g_igiAssertPressStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }

    if (zones[zd].button.state != 1) {
        zones[zd].button.state = 1;
        IgiZone_Invalidate(zd);
    }
}

extern "C" unsigned char __fastcall IgiEvnt_SetMfdMode(int mode)
{
    unsigned long zoneMask;
    int buttonZone;

    if (g_igiListDragMode) {
        return 0;
    }

    if (provisional_Igizone_066b80(IGI_ZONE_POPUP_MENU)) {
        IgiPopup_ToggleInline(IGI_ZONE_POPUP_MENU);
    }

    if (!(igidisp_debugFlags_347914 & 1) && mode == 4 && !NetSession_IsActive()) {
        return 0;
    }

    g_igiOrderMode = mode;
    IgiEvnt_SetMode(0);

    switch (mode) {
        case 1:
            IgiZone_DispatchEvent(IGI_ZONE_BUILD_LIST, 1);
            IgiZone_SetStatus(IGI_ZONE_BUILD_DECONSTRUCT_BTN, 1);
            IgiZone_SetStatus(IGI_ZONE_BUILD_UPGRADE_BTN, 1);
            if (g_igiActiveBuildTab >= 2 && g_igiActiveBuildTab <= 3) {
                IgiZone_SetStatus(IGI_ZONE_BUILD_DECONSTRUCT_BTN, 0);
                IgiZone_SetStatus(IGI_ZONE_BUILD_UPGRADE_BTN, 0);
            }
            switch (g_igiActiveBuildTab) {
                case 0:
                    IgiBuild_RefreshUnitList();
                    break;
                case 1:
                    IgiBuild_RefreshBuildingList();
                    break;
                case 2:
                    IgiBuild_RefreshInfiltratedUnitList();
                    break;
                case 3:
                    IgiBuild_RefreshInfiltratedBuildingList();
                    break;
            }
            IgiZone_Invalidate(IGI_ZONE_BUILD_LIST);
            IgiDisp_MarkPanelsDirty();
            zoneMask = 0x2;
            buttonZone = IGI_ZONE_MFD_BUILD_BTN;
            break;

        case 2:
            zoneMask = g_igiOrdersTab ? 0x8 : 0x4;
            buttonZone = IGI_ZONE_MFD_ORDERS_BTN;
            break;

        case 3:
            zoneMask = g_igiTrailsTab ? 0x20 : 0x10;
            buttonZone = IGI_ZONE_MFD_TRAILS_BTN;
            break;

        case 4:
            zoneMask = 0x40;
            buttonZone = IGI_ZONE_MFD_COMMS_BTN;
            break;

        case 5:
            zoneMask = 0x80;
            buttonZone = IGI_ZONE_MFD_SPECIAL_BTN;
            break;

        case 6:
            zoneMask = 0x100;
            buttonZone = IGI_ZONE_MFD_OPTIONS_BTN;
            break;

        default:
            g_errorFile = DR_STR(retail_source_path_001f8ff4,
                                 "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
            g_errorLine = 1657;
            Game_Error(4, DR_STR(g_igiEvntInvalidMfdModeFormat, "Invalid mfd mode [%d]"), mode);
            break;
    }

    IgiEvnt_ReleaseStdButtonInline(IGI_ZONE_MFD_BUILD_BTN);
    IgiEvnt_ReleaseStdButtonInline(IGI_ZONE_MFD_ORDERS_BTN);
    IgiEvnt_ReleaseStdButtonInline(IGI_ZONE_MFD_TRAILS_BTN);
    IgiEvnt_ReleaseStdButtonInline(IGI_ZONE_MFD_COMMS_BTN);
    IgiEvnt_ReleaseStdButtonInline(IGI_ZONE_MFD_SPECIAL_BTN);
    IgiEvnt_ReleaseStdButtonInline(IGI_ZONE_MFD_OPTIONS_BTN);

    IgiEvnt_PressStdButtonInline(buttonZone);
    provisional_Igizone_66c80(zoneMask);
    IgiDisp_MarkPanelsDirty();

    return 1;
}

// Clean-room reconstruction of DKREIGN.EXE RVA [0xc0580, 0xc0977) (1015 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (lines 11020-11080; inlined popup helpers at lines 1000, 1012).
// Entry symbol: @Igievnt_NotifyNetworkEvent@4 (existing binding alias: @Interface_HandleNetTimeout@4).

#include "igizone.h"
#include "retail_strings.h"

struct Slist;

enum {
    IGI_ZONE_NET_TIMEOUT_LIST = 0x12,
    IGI_ZONE_NET_TIMEOUT_POPUP = 0x14,
    IGI_ZONE_NET_WAIT_POPUP = 0x16,
    ZT_POPUP = 3
};

struct NetEventInfo {
    int type;
    int timedOutNodes[8];
};

extern "C" {
// Existing bound / claimed functions
void __fastcall Game_Assert(int line, const char *file, const char *condition);  // RVA 0x28740
void __cdecl Game_Report(int level, const char *format, ...);                    // RVA 0x61c90
void __fastcall Slist_Clear(Slist *list);                                        // RVA 0x34f60
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              void *data, int itemId, int width);                // RVA 0x34d30
void __fastcall IgiZone_SetStatus(int zd, int status);                           // RVA 0x66ad0
unsigned char __fastcall provisional_Igizone_066b80(int zd);                              // RVA 0x66b80
const char *__fastcall provisional_sub_23d0(int team);                            // RVA 0x23d0
signed char __fastcall NetSlot_GetTeam(int slot);                                // RVA 0x190760

// Proposed semantic alias for existing placeholder binding @f_acd80@8 (RVA 0xacd80)
void __fastcall IgiPopup_SetPending(int zd, int pending);                        // RVA 0xacd80

// Existing bound globals
extern const char *g_reportFile;                                                 // RVA 0x327608
extern int g_reportLine;                                                         // RVA 0x32772c
extern int g_igiMapDragMode;                                                           // RVA 0x343ce8
extern int g_igiListDragMode;                                                           // RVA 0x343cec
Slist *g_igiCommListBox = {};                                                  // RVA 0x347608

// Proposed semantic bindings / aliases for .data strings (pending binding review)
extern char g_igiEvntNetAssertInfo[];                                            // RVA 0x1fa370: "info"
extern char g_igiEvntNetAssertFile[];                                            // RVA 0x1fa378: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" (retail_source_path_001fa378)
extern char g_igiEvntNetTimeoutFile[];                                           // RVA 0x1fa39c: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" (retail_source_path_001fa39c)
extern char g_igiEvntNetTimeoutFmt[];                                            // RVA 0x1fa3c0: "Timeout on node %d : Team %d : Name %s"
extern char g_igiEvntNetUnknownFile[];                                           // RVA 0x1fa3e8: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" (retail_source_path_001fa3e8)
extern char g_igiEvntNetUnknownFmt[];                                            // RVA 0x1fa40c: "Unknown network event [%d]"
extern char g_igiPopupSetPendingCond[];                                          // RVA 0x1f8a88: "igi_nfo.zone.data[zd].type == ZT_POPUP" (alias for _s_1f8a88)
extern char g_igiPopupSetPendingFile[];                                          // RVA 0x1f8ab0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" (alias for _s_1f8ab0)
extern char g_igiPopupToggleCond[];                                              // RVA 0x1f8b10: "igi_nfo.zone.data[zd].type == ZT_POPUP" (alias for _s_1f8b10)
extern char g_igiPopupToggleFile[];                                              // RVA 0x1f8b38: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" (alias for _s_1f8b38)
}

static inline void __fastcall IgiPopup_SetPendingInline(int zd, int pending)
{
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_AT(1000, g_igiPopupSetPendingFile, g_igiPopupSetPendingCond,
                     "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }
    zones[zd].popupValue = pending;
}

static inline unsigned char __fastcall IgiPopup_Toggle(int zd, int callPendingOutOfLine)
{
    if (zones[zd].type != ZT_POPUP) {
        DR_ASSERT_AT(1012, g_igiPopupToggleFile, g_igiPopupToggleCond,
                     "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }

    if (provisional_Igizone_066b80(zd)) {
        IgiZone_SetStatus(zd, 0);
    } else if (!g_igiMapDragMode && !g_igiListDragMode) {
        IgiPopup_SetPendingInline(zd, 0);
        IgiZone_SetStatus(zd, 1);
    } else if (callPendingOutOfLine) {
        IgiPopup_SetPending(zd, 1);
    } else {
        IgiPopup_SetPendingInline(zd, 1);
    }

    return provisional_Igizone_066b80(zd);
}

extern "C" void __fastcall Igievnt_NotifyNetworkEvent(const NetEventInfo *info)
{
    if (!info) {
        DR_ASSERT_AT(11020, g_igiEvntNetAssertFile, g_igiEvntNetAssertInfo, "info");
    }

    switch (info->type) {
    case 0: {
        Slist_Clear(g_igiCommListBox);
        for (int node = 0; node < 8; ++node) {
            if (info->timedOutNodes[node]) {
                g_reportFile = DR_STR(g_igiEvntNetTimeoutFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
                g_reportLine = 11036;
                Game_Report(
                    0x1000,
                    DR_STR(g_igiEvntNetTimeoutFmt, "Timeout on node %d : Team %d : Name %s"),
                    node,
                    (int)NetSlot_GetTeam(node),
                    provisional_sub_23d0((int)NetSlot_GetTeam(node)));

                Slist_AddItem(
                    g_igiCommListBox,
                    -4,
                    provisional_sub_23d0((int)NetSlot_GetTeam(node)),
                    0,
                    node,
                    (zones[IGI_ZONE_NET_TIMEOUT_LIST].rx - zones[IGI_ZONE_NET_TIMEOUT_LIST].lx) + 1);
            }
        }
        if (!provisional_Igizone_066b80(IGI_ZONE_NET_TIMEOUT_POPUP)) {
            IgiPopup_Toggle(IGI_ZONE_NET_TIMEOUT_POPUP, 0);
        }
        break;
    }

    case 1:
        if (!provisional_Igizone_066b80(IGI_ZONE_NET_WAIT_POPUP)) {
            IgiPopup_Toggle(IGI_ZONE_NET_WAIT_POPUP, 0);
        }
        break;

    case 2:
        if (provisional_Igizone_066b80(IGI_ZONE_NET_TIMEOUT_POPUP)) {
            IgiPopup_Toggle(IGI_ZONE_NET_TIMEOUT_POPUP, 1);
        }
        if (provisional_Igizone_066b80(IGI_ZONE_NET_WAIT_POPUP)) {
            IgiPopup_Toggle(IGI_ZONE_NET_WAIT_POPUP, 1);
        }
        break;

    default:
        g_reportFile = DR_STR(g_igiEvntNetUnknownFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 11080;
        Game_Report(
            1,
            DR_STR(g_igiEvntNetUnknownFmt, "Unknown network event [%d]"),
            info->type);
        break;
    }
}

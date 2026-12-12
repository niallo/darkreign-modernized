// Port LP64 override for src/igievnt_on_confirm_popup_zone.cpp.
// Uses canonical zones[17].type and zones[17].popupValue (igizone.h)
// instead of detached interior zone globals.
#include "igizone.h"
#include "retail_strings.h"

extern "C" {
extern int g_runMode;
extern int g_igiMapDragMode;
extern int g_igiListDragMode;

extern const char g_igiPopupIsPendingCond[];
extern const char g_igiPopupIsPendingFile[];
extern const char g_igiPopupToggleCond[];
extern const char g_igiPopupToggleFile[];
extern const char g_igiPopupSetPendingCond[];
extern const char g_igiPopupSetPendingFile[];

int __fastcall NetSession_IsActive();
void __fastcall Game_Assert(int line, const char *file, const char *cond);
unsigned char __fastcall provisional_Igizone_066b80(int zone);
void __fastcall IgiZone_SetStatus(int zone, int status);

void __fastcall IgiEvnt_OnConfirmPopupZone(int eventId) {
    switch (eventId) {
    case 0:
        IgiZone_Invalidate(17);
        Igidisp_DrawZone(17);
        break;
    case 3:
        if (!NetSession_IsActive())
            g_runMode = 4;
        break;
    case 4:
        if (!NetSession_IsActive())
            g_runMode = 3;
        break;
    case 5:
        if (zones[17].type != 3)
            Game_Assert(0x3db, DR_STR(g_igiPopupIsPendingFile, "D:\\Dev\\Projects\\DarkReign\\Igizone.c"),
                        DR_STR(g_igiPopupIsPendingCond, "zone->type == IGIZONE_POPUP"));
        if (!zones[17].popupValue)
            break;
        if (zones[17].type != 3)
            Game_Assert(0x3f4, DR_STR(g_igiPopupToggleFile, "D:\\Dev\\Projects\\DarkReign\\Igizone.c"),
                        DR_STR(g_igiPopupToggleCond, "zone->type == IGIZONE_POPUP"));
        if (provisional_Igizone_066b80(17)) {
            IgiZone_SetStatus(17, 0);
            provisional_Igizone_066b80(17);
        } else if (!g_igiMapDragMode && !g_igiListDragMode) {
            if (zones[17].type != 3)
                Game_Assert(0x3e8, DR_STR(g_igiPopupSetPendingFile, "D:\\Dev\\Projects\\DarkReign\\Igizone.c"),
                            DR_STR(g_igiPopupSetPendingCond, "zone->type == IGIZONE_POPUP"));
            zones[17].popupValue = 0;
            IgiZone_SetStatus(17, 1);
            provisional_Igizone_066b80(17);
        } else {
            if (zones[17].type != 3)
                Game_Assert(0x3e8, DR_STR(g_igiPopupSetPendingFile, "D:\\Dev\\Projects\\DarkReign\\Igizone.c"),
                            DR_STR(g_igiPopupSetPendingCond, "zone->type == IGIZONE_POPUP"));
            zones[17].popupValue = 1;
            provisional_Igizone_066b80(17);
        }
        break;
    default:
        break;
    }
}
}

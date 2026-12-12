// Retail RVA 0xb51e0 (187 B, [0xb51e0, 0xb529b)), profile vc42-squad.
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c
//   - inlined IgiEvnt_PressStdButton (line 1463)
//   - inlined IgiEvnt_ReleaseStdButton (line 1479)
// Symbol: @IgiEvnt_OnTopBarButton6@4

#include "retail_strings.h"

enum {
    IGI_ZONE_TOP_BAR_BUTTON_6 = 0x1d,
    IGI_ZONE_TYPE_STDBTN = 0,
    IGI_EVENT_DRAW = 0,
    IGI_EVENT_RESET = 1,
    IGI_EVENT_INPUT = 2,
    IGI_INPUT_MOUSE_CLICK = 0x200
};

struct IgiZoneEntry {
    int type;
#ifdef DR_PORT_LP64
    unsigned char pad04[36];
    int pressed;
    unsigned char pad20[136 - 44];
#else
    unsigned char pad04[0x18];
    int pressed;
    unsigned char pad20[0x54];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(IgiZoneEntry) == 136, "IgiZoneEntry LP64 stride");
#endif

extern "C" {
extern const char retail_source_path_001f8e78[];
extern const char g_igiAssertPressStdButtonType[];
extern const char retail_source_path_001f8f00[];
extern const char g_igiAssertReleaseStdButtonType[];

extern IgiZoneEntry proposed_zones[];
extern int g_igiInputEventType;
extern void *g_igiSelectedUnit;
extern int g_igiSelectedUnits;
extern int g_viewTeam;

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall Igidisp_DrawTopBarButton(int zoneId);
void __fastcall IgiZone_Invalidate(int zoneId);
void __fastcall IgiEvnt_SetMode(int mode);
void __fastcall provisional_Orders_c_routine_at_0xd20c0(int team, void *selectedUnits);
}

static inline void IgiEvnt_PressStdButtonInline(int zoneId) {
    if (proposed_zones[zoneId].type != IGI_ZONE_TYPE_STDBTN) {
        DR_ASSERT_AT(1463, retail_source_path_001f8e78, g_igiAssertPressStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (proposed_zones[zoneId].pressed != 1) {
        proposed_zones[zoneId].pressed = 1;
        IgiZone_Invalidate(zoneId);
    }
}

static inline void IgiEvnt_ReleaseStdButtonInline(int zoneId) {
    if (proposed_zones[zoneId].type != IGI_ZONE_TYPE_STDBTN) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00, g_igiAssertReleaseStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (proposed_zones[zoneId].pressed != 0) {
        proposed_zones[zoneId].pressed = 0;
        IgiZone_Invalidate(zoneId);
    }
}

extern "C" void __fastcall IgiEvnt_OnTopBarButton6(int eventType) {
    switch (eventType) {
    case IGI_EVENT_DRAW:
        Igidisp_DrawTopBarButton(IGI_ZONE_TOP_BAR_BUTTON_6);
        break;
    case IGI_EVENT_RESET:
        IgiEvnt_ReleaseStdButtonInline(IGI_ZONE_TOP_BAR_BUTTON_6);
        break;
    case IGI_EVENT_INPUT:
        if (g_igiInputEventType == IGI_INPUT_MOUSE_CLICK) {
            IgiEvnt_SetMode(0);
            IgiEvnt_PressStdButtonInline(IGI_ZONE_TOP_BAR_BUTTON_6);
            if (g_igiSelectedUnit != 0) {
                provisional_Orders_c_routine_at_0xd20c0(g_viewTeam, &g_igiSelectedUnits);
            }
        }
        break;
    }
}

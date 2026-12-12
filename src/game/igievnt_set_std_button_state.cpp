// Retail RVA 0xadcf0 (271 B, [0xadcf0, 0xaddff)), profile vc42-squad.
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (lines 1494-1495, with
// inlined IgiEvnt_PressStdButton lines 1462-1463 and IgiEvnt_ReleaseStdButton
// lines 1478-1479).
// Queue symbol: provisional_sub_adcf0 -> semantic symbol: @IgiEvnt_SetStdButtonState@8.

#include "retail_strings.h"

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
extern const char retail_source_path_001f8f3c[];
extern const char g_igiSetStdButtonZoneRangeExpr[];
extern const char retail_source_path_001f8f88[];
extern const char g_igiAssertSetStdButtonType[];
extern const char retail_source_path_001f8e2c[];
extern const char g_igiBtnDownZoneRangeExpr[];
extern const char retail_source_path_001f8e78[];
extern const char g_igiAssertPressStdButtonType[];
extern const char retail_source_path_001f8eb4[];
extern const char g_igiBtnUpZoneRangeExpr[];
extern const char retail_source_path_001f8f00[];
extern const char g_igiAssertReleaseStdButtonType[];
extern IgiZoneEntry proposed_zones[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall IgiZone_Invalidate(int zoneId);
}

static inline void __fastcall IgiEvnt_PressStdButtonInline(int zoneId) {
    if (zoneId < 0 || zoneId >= 98) {
        DR_ASSERT_AT(1462, retail_source_path_001f8e2c, g_igiBtnDownZoneRangeExpr, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (proposed_zones[zoneId].type != 0) {
        DR_ASSERT_AT(1463, retail_source_path_001f8e78, g_igiAssertPressStdButtonType, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (proposed_zones[zoneId].pressed != 1) {
        proposed_zones[zoneId].pressed = 1;
        IgiZone_Invalidate(zoneId);
    }
}

static inline void __fastcall IgiEvnt_ReleaseStdButtonInline(int zoneId) {
    if (zoneId < 0 || zoneId >= 98) {
        DR_ASSERT_AT(1478, retail_source_path_001f8eb4, g_igiBtnUpZoneRangeExpr, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (proposed_zones[zoneId].type != 0) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00, g_igiAssertReleaseStdButtonType, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (proposed_zones[zoneId].pressed != 0) {
        proposed_zones[zoneId].pressed = 0;
        IgiZone_Invalidate(zoneId);
    }
}

extern "C" void __fastcall IgiEvnt_SetStdButtonState(int zoneId, int pressed) {
    if (zoneId < 0 || zoneId >= 98) {
        DR_ASSERT_AT(1494, retail_source_path_001f8f3c, g_igiSetStdButtonZoneRangeExpr, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (proposed_zones[zoneId].type != 0) {
        DR_ASSERT_AT(1495, retail_source_path_001f8f88, g_igiAssertSetStdButtonType, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (pressed) {
        IgiEvnt_PressStdButtonInline(zoneId);
    } else {
        IgiEvnt_ReleaseStdButtonInline(zoneId);
    }
}

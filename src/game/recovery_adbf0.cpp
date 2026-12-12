// Retail RVA 0xadbf0 (114 B, [0xadbf0, 0xadc62)), profile vc42-squad.
// Existing binding: @IgiEvnt_PressStdButton@4.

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
extern const char retail_source_path_001f8e2c[];
extern const char g_igiBtnDownZoneRangeExpr[];
extern const char retail_source_path_001f8e78[];
extern const char g_igiAssertPressStdButtonType[];
extern IgiZoneEntry proposed_zones[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall IgiZone_Invalidate(int zoneId);
}

extern "C" void __fastcall IgiEvnt_PressStdButton(int zoneId) {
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

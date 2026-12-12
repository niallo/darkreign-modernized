// Retail RVA 0xadc70 (113 B, [0xadc70, 0xadce1)), profile vc42-squad.
// New semantic symbol: @IgiEvnt_ReleaseStdButton@4 (paired with @IgiEvnt_PressStdButton@4).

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
extern const char retail_source_path_001f8eb4[];
extern const char g_igiBtnUpZoneRangeExpr[];
extern const char retail_source_path_001f8f00[];
extern const char g_igiAssertReleaseStdButtonType[];
extern IgiZoneEntry proposed_zones[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall IgiZone_Invalidate(int zoneId);
}

extern "C" void __fastcall IgiEvnt_ReleaseStdButton(int zoneId) {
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

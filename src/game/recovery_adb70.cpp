#include "retail_strings.h"

/*
 * Retail RVA 0xadb70 (113 bytes), queue symbol provisional_sub_adb70.
 * Source: D:\Dev\Projects\DarkReign\Igievnt.c (lines 1446-1447).
 * Updates a standard button zone's state and invalidates the zone if it changed.
 */

struct IgiZoneEntry {
    int type;
#ifdef DR_PORT_LP64
    unsigned char pad04[76];
    int buttonState;
    unsigned char pad48[136 - 84];
#else
    unsigned char pad04[0x40];
    int buttonState;
    unsigned char pad48[0x2c];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(IgiZoneEntry) == 136, "IgiZoneEntry LP64 stride");
#endif

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall IgiZone_Invalidate(int zoneId);

extern char g_igiEvntAssertFileLine1446[];
extern char g_igiAssertCondZoneRange[];
extern char g_igiEvntAssertFile[];
extern char g_igiStdBtnTypeCond[];
extern IgiZoneEntry proposed_zones[98];
}

extern "C" void __fastcall IgiZone_SetStdButtonState(int zoneId, int state)
{
    if (zoneId < 0 || zoneId >= 98) {
        DR_ASSERT_AT(1446, g_igiEvntAssertFileLine1446, g_igiAssertCondZoneRange, "zd>=0 && zd<ZD_MAXIMUM");
    }

    if (proposed_zones[zoneId].type != 0) {
        DR_ASSERT_AT(1447, g_igiEvntAssertFile, g_igiStdBtnTypeCond, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }

    if (proposed_zones[zoneId].buttonState != state) {
        proposed_zones[zoneId].buttonState = state;
        IgiZone_Invalidate(zoneId);
    }
}

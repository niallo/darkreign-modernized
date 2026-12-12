// Retail RVA 0xb8ed0 (566 B, [0xb8ed0, 0xb9106)), profile vc42-squad.
// Existing binding: @IgiEvnt_OnCommNoPlayersButton@4.
// Source file clue: D:\Dev\Projects\DarkReign\Igievnt.c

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
extern const char retail_source_path_001f8e78[];
extern const char g_igiAssertPressStdButtonType[];
extern const char retail_source_path_001f8f00[];
extern const char g_igiAssertReleaseStdButtonType[];
extern IgiZoneEntry proposed_zones[];
extern int igi_3472a0;

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall IgiZone_Invalidate(int zoneId);
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int flag);
void __fastcall IgiEvnt_PressStdButton(int zoneId);
}

static __inline void IgiEvnt_ReleaseStdButtonInline(int zoneId) {
    if (proposed_zones[zoneId].type != 0) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00, g_igiAssertReleaseStdButtonType, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (proposed_zones[zoneId].pressed != 0) {
        proposed_zones[zoneId].pressed = 0;
        IgiZone_Invalidate(zoneId);
    }
}

static __inline void IgiEvnt_PressStdButtonInline(int zoneId) {
    if (proposed_zones[zoneId].type != 0) {
        DR_ASSERT_AT(1463, retail_source_path_001f8e78, g_igiAssertPressStdButtonType, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (proposed_zones[zoneId].pressed != 1) {
        proposed_zones[zoneId].pressed = 1;
        IgiZone_Invalidate(zoneId);
    }
}

extern "C" void __fastcall IgiEvnt_OnCommNoPlayersButton(int event) {
    if (IgiEvnt_HandleButtonEvent(0x4b, event, 1) == 1) {
        int mode = 1;
        if (igi_3472a0 == 1) {
            mode = 5;
        }
        IgiEvnt_ReleaseStdButtonInline(0x4a);
        IgiEvnt_ReleaseStdButtonInline(0x4b);
        IgiEvnt_ReleaseStdButtonInline(0x4c);
        IgiEvnt_ReleaseStdButtonInline(0x4d);
        IgiEvnt_ReleaseStdButtonInline(0x4e);
        igi_3472a0 = mode;
        switch (mode) {
        case 0:
            IgiEvnt_PressStdButtonInline(0x4a);
            break;
        case 1:
            IgiEvnt_PressStdButtonInline(0x4b);
            break;
        case 2:
            IgiEvnt_PressStdButtonInline(0x4c);
            break;
        case 3:
            IgiEvnt_PressStdButton(0x4d);
            break;
        case 4:
            IgiEvnt_PressStdButton(0x4e);
            break;
        }
    }
}

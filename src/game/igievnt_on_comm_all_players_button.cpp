// GOG 2.1.0.46 DKREIGN.EXE RVA [0xb8c80, 0xb8ec8) (584 B), Igievnt.c.
// Queue/existing binding: @IgiEvnt_OnCommAllPlayersButton@4; vc42-squad.
// _igi_3472a0 is the existing comm-filter mode binding. Zone 0x4a is All Players.
// Shared _zones + zoneId*116 + 8/+36 owns the type/button-state operands.
#include "retail_strings.h"
#include "igizone.h"

extern "C" {
extern const char retail_source_path_001f8e78[];
extern const char g_igiAssertPressStdButtonType[];
extern const char retail_source_path_001f8f00[];
extern const char g_igiAssertReleaseStdButtonType[];

extern int igi_3472a0;

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall IgiZone_Invalidate(int zoneId);
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int flag);
void __fastcall IgiEvnt_PressStdButton(int zoneId);
}

static __inline void IgiEvnt_ReleaseStdButtonInline(int zoneId) {
    if (zones[zoneId].type != 0) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00, g_igiAssertReleaseStdButtonType, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zoneId].button.state != 0) {
        zones[zoneId].button.state = 0;
        IgiZone_Invalidate(zoneId);
    }
}

static __inline void IgiEvnt_PressStdButtonInline(int zoneId) {
    if (zones[zoneId].type != 0) {
        DR_ASSERT_AT(1463, retail_source_path_001f8e78, g_igiAssertPressStdButtonType, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zoneId].button.state != 1) {
        zones[zoneId].button.state = 1;
        IgiZone_Invalidate(zoneId);
    }
}

extern "C" void __fastcall IgiEvnt_OnCommAllPlayersButton(int event) {
    if (IgiEvnt_HandleButtonEvent(0x4a, event, 1) == 1) {
        int mode = 0;
        if (igi_3472a0 == 0) {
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

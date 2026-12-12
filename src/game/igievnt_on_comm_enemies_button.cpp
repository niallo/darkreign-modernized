// Retail RVA 0xb95c0 (566 B, [0xb95c0, 0xb97f6)), profile vc42-squad.
// Source file clue: D:\Dev\Projects\DarkReign\Igievnt.c
// Existing binding: @IgiEvnt_OnCommEnemiesButton@4.

#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "retail_strings.h"

extern "C" {
extern const char retail_source_path_001f8e78[];
extern const char g_igiAssertPressStdButtonType[];
extern const char retail_source_path_001f8f00[];
extern const char g_igiAssertReleaseStdButtonType[];
extern int igi_3472a0; // RVA 0x3472a0 (active comm mode)

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall IgiEvnt_PressStdButton(int zoneId); // RVA 0xadbf0
}

static inline void ReleaseCommStdButton(int zoneId)
{
    if (zones[zoneId].type != 0) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00, g_igiAssertReleaseStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zoneId].button.state != 0) {
        zones[zoneId].button.state = 0;
        IgiZone_Invalidate(zoneId);
    }
}

static inline void PressCommStdButton(int zoneId)
{
    if (zones[zoneId].type != 0) {
        DR_ASSERT_AT(1463, retail_source_path_001f8e78, g_igiAssertPressStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zoneId].button.state != 1) {
        zones[zoneId].button.state = 1;
        IgiZone_Invalidate(zoneId);
    }
}

extern "C" void __fastcall IgiEvnt_OnCommEnemiesButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x4e, event, 1) == 1) {
        int mode = 4;
        if (igi_3472a0 == 4) {
            mode = 5;
        }
        ReleaseCommStdButton(0x4a);
        ReleaseCommStdButton(0x4b);
        ReleaseCommStdButton(0x4c);
        ReleaseCommStdButton(0x4d);
        ReleaseCommStdButton(0x4e);
        igi_3472a0 = mode;
        switch (mode) {
        case 0:
            PressCommStdButton(0x4a);
            break;
        case 1:
            PressCommStdButton(0x4b);
            break;
        case 2:
            PressCommStdButton(0x4c);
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

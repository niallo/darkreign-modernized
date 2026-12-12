// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xb9370, 0xb95a6) (566 bytes).
// Source unit: Igievnt.c (bound symbol @IgiEvnt_OnCommNeutralsButton@4).
// Handles the communications Neutrals button (zone 0x4d): toggles the active
// comm filter mode (igi_3472a0, RVA 0x3472a0) between 3 and 5, releases the
// five comm filter buttons (zones 0x4a..0x4e), updates igi_3472a0, and presses
// the button corresponding to the newly active comm filter mode.

#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "retail_strings.h"

void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern "C" {
// Bound globals (config/bindings.json)
extern int igi_3472a0; // RVA 0x3472a0 (_igi_3472a0): current IGI comm mode

// Externally bound retail string literals (config/bindings.json)
extern const char retail_source_path_001f8f00[];     // RVA 0x1f8f00: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f8e78[];     // RVA 0x1f8e78: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertReleaseStdButtonType[]; // RVA 0x1f8ed8: "igi_nfo.zone.data[zd].type == ZT_STDBTN"
extern const char g_igiAssertPressStdButtonType[];   // RVA 0x1f8e50: "igi_nfo.zone.data[zd].type == ZT_STDBTN"

// Bound callee (config/bindings.json)
void __fastcall IgiEvnt_PressStdButton(int zd);      // RVA 0xadbf0 (@IgiEvnt_PressStdButton@4)
}

enum {
    ZT_STDBTN = 0
};

static inline void ReleaseStdButton(int zd)
{
    if (zones[zd].type != ZT_STDBTN) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00,
                     g_igiAssertReleaseStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zd].button.state != 0) {
        zones[zd].button.state = 0;
        IgiZone_Invalidate(zd);
    }
}

static inline void PressStdButtonInline(int zd)
{
    if (zones[zd].type != ZT_STDBTN) {
        DR_ASSERT_AT(1463, retail_source_path_001f8e78,
                     g_igiAssertPressStdButtonType,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zd].button.state != 1) {
        zones[zd].button.state = 1;
        IgiZone_Invalidate(zd);
    }
}

extern "C" void __fastcall IgiEvnt_OnCommNeutralsButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x4d, event, 1) == 1) {
        int mode = 3;
        if (igi_3472a0 == mode) {
            mode = 5;
        }

        ReleaseStdButton(0x4a);
        ReleaseStdButton(0x4b);
        ReleaseStdButton(0x4c);
        ReleaseStdButton(0x4d);
        ReleaseStdButton(0x4e);

        igi_3472a0 = mode;

        switch (mode) {
            case 0:
                PressStdButtonInline(0x4a);
                break;
            case 1:
                PressStdButtonInline(0x4b);
                break;
            case 2:
                PressStdButtonInline(0x4c);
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

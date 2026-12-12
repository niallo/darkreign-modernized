// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xade00, 0xae0c9) (713 bytes).
// Source unit: Igievnt.c (bound symbol @IgiEvnt_SetMode@4; legacy alias @f_ade00@4).
// Sets the active in-game interface action mode (0..AM_MAXIMUM-1, toggling to 0
// if already active), releases the seven mode standard buttons, updates the
// current mode global (igi_343ce4, RVA 0x343ce4), and presses the button
// corresponding to the newly selected mode.

#include "igizone.h"
#include "retail_strings.h"

void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern "C" {
// Bound globals (config/bindings.json)
extern int g_igiActionMode; // RVA 0x343ce4 (_igi_343ce4): current IGI action mode

// Externally bound retail string literals (proposed COFF bindings in handoff)
extern const char retail_source_path_001f8fd0[];       // RVA 0x1f8fd0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f8f00[];       // RVA 0x1f8f00: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f8e78[];       // RVA 0x1f8e78: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertNewModeBounds[];          // RVA 0x1f8fac: "newmode>=0 && newmode<AM_MAXIMUM"
extern const char g_igiAssertReleaseStdButtonType[];   // RVA 0x1f8ed8: "igi_nfo.zone.data[zd].type == ZT_STDBTN"
extern const char g_igiAssertPressStdButtonType[];     // RVA 0x1f8e50: "igi_nfo.zone.data[zd].type == ZT_STDBTN"

// Unbound callee (proposed for config/bindings.json)
void __fastcall IgiEvnt_PressStdButton(int zd);        // RVA 0xadbf0 (@IgiEvnt_PressStdButton@4)
}

enum {
    ZT_STDBTN = 0,
    AM_MAXIMUM = 17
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

extern "C" void __fastcall IgiEvnt_SetMode(int newmode)
{
    if (newmode < 0 || newmode >= AM_MAXIMUM) {
        DR_ASSERT_AT(1510, retail_source_path_001f8fd0,
                     g_igiAssertNewModeBounds,
                     "newmode>=0 && newmode<AM_MAXIMUM");
    }

    if (newmode == g_igiActionMode) {
        newmode = 0;
    }

    ReleaseStdButton(0x1b);
    ReleaseStdButton(0x1c);
    ReleaseStdButton(0x3b);
    ReleaseStdButton(0x59);
    ReleaseStdButton(0x17);
    ReleaseStdButton(0x18);
    ReleaseStdButton(0x19);

    g_igiActionMode = newmode;

    switch (newmode) {
        case 3:
            PressStdButtonInline(0x1b);
            break;
        case 4:
            PressStdButtonInline(0x1c);
            break;
        case 6:
            PressStdButtonInline(0x3b);
            break;
        case 10:
            IgiEvnt_PressStdButton(0x59);
            break;
        case 11:
            IgiEvnt_PressStdButton(0x17);
            break;
        case 12:
            IgiEvnt_PressStdButton(0x18);
            break;
        case 13:
            IgiEvnt_PressStdButton(0x19);
            break;
    }
}

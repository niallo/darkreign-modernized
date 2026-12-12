// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xb9120, 0xb9356) (566 bytes).
// Source unit: Igievnt.c (bound symbol @IgiEvnt_OnCommAlliesButton@4).
// Handles the Communications panel "Allies" button (zone 0x4c): toggles the
// active communications tab (igi_3472a0, RVA 0x3472a0) between tab 2 (Allies)
// and tab 5 (none), releases all five comm-tab standard buttons (0x4a..0x4e),
// and presses the button for the newly active tab.

#include "igizone.h"
#include "retail_strings.h"

void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern "C" {
// Bound globals (config/bindings.json)
extern int igi_3472a0; // RVA 0x3472a0 (_igi_3472a0): current IGI comm tab

// Externally bound retail string literals (config/bindings.json)
extern const char retail_source_path_001f8f00[];       // RVA 0x1f8f00: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char retail_source_path_001f8e78[];       // RVA 0x1f8e78: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertReleaseStdButtonType[];   // RVA 0x1f8ed8: "igi_nfo.zone.data[zd].type == ZT_STDBTN"
extern const char g_igiAssertPressStdButtonType[];     // RVA 0x1f8e50: "igi_nfo.zone.data[zd].type == ZT_STDBTN"

// Bound callees (config/bindings.json)
int __fastcall IgiEvnt_HandleButtonEvent(int zd, int event, int parameter); // RVA 0xb2330
void __fastcall IgiEvnt_PressStdButton(int zd);                             // RVA 0xadbf0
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

static inline void SetCommTab(int newTab)
{
    if (igi_3472a0 == newTab) {
        newTab = 5;
    }

    ReleaseStdButton(0x4a);
    ReleaseStdButton(0x4b);
    ReleaseStdButton(0x4c);
    ReleaseStdButton(0x4d);
    ReleaseStdButton(0x4e);

    igi_3472a0 = newTab;

    switch (newTab) {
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

extern "C" void __fastcall IgiEvnt_OnCommAlliesButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x4c, event, 1) == 1) {
        SetCommTab(2);
    }
}

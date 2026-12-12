// Clean-room reconstruction of DKREIGN.EXE RVA [0xbac90, 0xbad01) (113 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (inlined button helper at line 1447).
// Entry symbol: @IgiEvnt_OnSpecialSelfDestructButton@4.

#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "retail_strings.h"

enum {
    IGI_ZONE_SPECIAL_SELF_DESTRUCT_BUTTON = 0x5b,
    ZT_STDBTN = 0
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall Orders_QueueSelfDestruct(int owner, UnitList *units);           // RVA 0xd2610

extern unsigned char g_igiSelectionHasFlag25; // RVA 0x343da9
extern char g_igiStdBtnTypeCond[];            // RVA 0x1f8dc8: "igi_nfo.zone.data[zd].type == ZT_STDBTN"
extern char g_igiEvntAssertFile[];            // RVA 0x1f8df0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
}

static inline void __fastcall IgiEvnt_SetStdButtonActive(int zd, int active)
{
    if (zones[zd].type != ZT_STDBTN) {
        DR_ASSERT_AT(1447, g_igiEvntAssertFile, g_igiStdBtnTypeCond,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (active != zones[zd].button.active) {
        zones[zd].button.active = active;
        IgiZone_Invalidate(zd);
    }
}

extern "C" void __fastcall IgiEvnt_OnSpecialSelfDestructButton(int event)
{
    IgiEvnt_SetStdButtonActive(IGI_ZONE_SPECIAL_SELF_DESTRUCT_BUTTON, g_igiSelectionHasFlag25);
    if (IgiEvnt_HandleButtonEvent(IGI_ZONE_SPECIAL_SELF_DESTRUCT_BUTTON, event, 0) == 1) {
        if (g_igiSelectedUnit != 0) {
            Orders_QueueSelfDestruct(g_viewTeam, &g_igiSelectedUnits);
        }
    }
}

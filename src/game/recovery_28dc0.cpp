// Clean-room recovery of GOG 2.1.0.46 DKREIGN.EXE [0x28dc0, 0x28e59) (153 B)
// Queue symbol: provisional_sub_28dc0
// Source clue: D:\Dev\Projects\DarkReign\Igidisp.c lines 626-627
//   asserts: "zd>=0 && zd<ZD_MAXIMUM", "igi_nfo.zone.data[zd].type == ZT_STDBTN"
#include "igizone.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);
extern char proposed_range626[];
extern char proposed_file626[];
extern char proposed_type627[];
extern char proposed_file627[];
extern int g_igiActiveZone;
extern unsigned int g_igiMouseButtons;
}

extern "C" int __fastcall IgiDisp_GetStdButtonState(int zd) {
    if (zd < 0 || zd >= 98) {
        DR_ASSERT_FILE_AT(626, proposed_file626,
                          "D:\\Dev\\Projects\\DarkReign\\Igidisp.c",
                          proposed_range626, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (zones[zd].type != 0) {
        DR_ASSERT_FILE_AT(627, proposed_file627,
                          "D:\\Dev\\Projects\\DarkReign\\Igidisp.c",
                          proposed_type627,
                          "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }

    if (!zones[zd].button.active) {
        return 3;
    }
    if (zones[zd].button.state == 1) {
        return 2;
    }
    if (zd == g_igiActiveZone) {
        return (g_igiMouseButtons & 1) ? 2 : 1;
    }
    return 0;
}

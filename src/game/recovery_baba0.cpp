/*
 * Recovered from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x000baba0, size: 98 bytes
 * Queue symbol: @IgiEvnt_OnSpecialMorphButton@4
 * Source unit clue: D:\Dev\Projects\DarkReign\Igievnt.c (line 1447)
 */

#include "retail_strings.h"

struct IgiZoneEntry {
    int type;
#ifdef DR_PORT_LP64
    unsigned char reserved[76];
    int btnState;
    unsigned char tail[136 - 84];
#else
    int reserved[16];
    int btnState;
    int tail[11];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(IgiZoneEntry) == 136, "IgiZoneEntry LP64 stride");
#endif

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);
void __fastcall IgiZone_Invalidate(int zd);
int __fastcall IgiEvnt_HandleButtonEvent(int zd, int event, int kind);
void __fastcall IgiEvnt_SetMode(int mode);

extern char g_igiStdBtnTypeCond[];     /* RVA 0x1f8dc8: "igi_nfo.zone.data[zd].type == ZT_STDBTN" */
extern char g_igiEvntAssertFile[];     /* RVA 0x1f8df0: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" */
extern unsigned char igi_343da4;       /* RVA 0x343da4 */
extern IgiZoneEntry proposed_zones[];  /* RVA 0x343db4 */
}

extern "C" void __fastcall IgiEvnt_OnSpecialMorphButton(int event)
{
    int enabled = igi_343da4;

    if (proposed_zones[0x59].type != 0) {
        DR_ASSERT_AT(1447, g_igiEvntAssertFile, g_igiStdBtnTypeCond, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (proposed_zones[0x59].btnState != enabled) {
        proposed_zones[0x59].btnState = enabled;
        IgiZone_Invalidate(0x59);
    }
    if (IgiEvnt_HandleButtonEvent(0x59, event, 3) == 1) {
        IgiEvnt_SetMode(0xa);
    }
}

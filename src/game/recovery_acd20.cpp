/*
 * Recovered from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x000acd20, size: 91 bytes
 * Provisional queue symbol: provisional_sub_acd20
 * Source unit clue: D:\Dev\Projects\DarkReign\Igievnt.c (lines 986-987)
 */

#include "retail_strings.h"

struct IgiZoneEntry {
    int type;
#ifdef DR_PORT_LP64
    unsigned char reserved[36];
    int popupPending;
    unsigned char tail[136 - 44];
#else
    int reserved[6];
    int popupPending;
    int tail[21];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(IgiZoneEntry) == 136, "IgiZoneEntry LP64 stride");
#endif

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);

extern char g_igiZoneBoundsCond[];       /* RVA 0x1f89c4: "zd>=0 && zd<ZD_MAXIMUM" */
extern char retail_source_path_001f89dc[]; /* RVA 0x1f89dc: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" */
extern char g_igiPopupIsPendingCond[];   /* RVA 0x1f8a00: "igi_nfo.zone.data[zd].type == ZT_POPUP" */
extern char g_igiPopupIsPendingFile[];   /* RVA 0x1f8a28: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c" */
extern IgiZoneEntry proposed_zones[];    /* RVA 0x343db4 */
}

extern "C" int __fastcall IgiEvnt_IsPopupPending(int zd)
{
    if (zd < 0 || zd >= 0x62) {
        DR_ASSERT_AT(986, retail_source_path_001f89dc, g_igiZoneBoundsCond, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (proposed_zones[zd].type != 3) {
        DR_ASSERT_AT(987, g_igiPopupIsPendingFile, g_igiPopupIsPendingCond, "igi_nfo.zone.data[zd].type == ZT_POPUP");
    }
    return proposed_zones[zd].popupPending;
}

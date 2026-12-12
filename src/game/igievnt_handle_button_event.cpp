// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (Igievnt.c).
// Span: [0xb2330, 0xb258f) (607 bytes), profile: vc42-squad.
// Canonical symbol: @IgiEvnt_HandleButtonEvent@12
// Legacy aliases at 0xb2330: @IgiEvnt_ProcessButtonEvent@12, @f_b2330@12.

#include "igizone.h"
#include "igievnt_button_callbacks.h"
#include "retail_strings.h"

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall provisional_sub_2c5f0(int zd);

extern void *g_igiCantSelfDestructEffect;
extern void *g_msgSfxButtonClick;

extern const char retail_source_path_001f8e2c[];
extern const char retail_source_path_001f8e78[];
extern const char retail_source_path_001f8eb4[];
extern const char retail_source_path_001f8f00[];

extern const char g_igiBtnDownZoneRangeExpr[];
extern const char g_igiBtnDownZoneTypeExpr[];
extern const char g_igiBtnUpZoneRangeExpr[];
extern const char g_igiBtnUpZoneTypeExpr[];

static inline void IgiEvnt_PressStdBtn(int zd)
{
    if (zd < 0 || zd >= 98) {
        DR_ASSERT_AT(1462, retail_source_path_001f8e2c,
                     g_igiBtnDownZoneRangeExpr, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (zones[zd].type != 0) {
        DR_ASSERT_AT(1463, retail_source_path_001f8e78,
                     g_igiBtnDownZoneTypeExpr, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zd].button.state != 1) {
        zones[zd].button.state = 1;
        IgiZone_Invalidate(zd);
    }
}

static inline void IgiEvnt_ReleaseStdBtn(int zd)
{
    if (zd < 0 || zd >= 98) {
        DR_ASSERT_AT(1478, retail_source_path_001f8eb4,
                     g_igiBtnUpZoneRangeExpr, "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (zones[zd].type != 0) {
        DR_ASSERT_AT(1479, retail_source_path_001f8f00,
                     g_igiBtnUpZoneTypeExpr, "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zd].button.state != 0) {
        zones[zd].button.state = 0;
        IgiZone_Invalidate(zd);
    }
}

int __fastcall IgiEvnt_HandleButtonEvent(int zd, int event, int parameter)
{
    switch (event) {
    case 0:
        provisional_sub_2c5f0(zd);
        return 0;

    case 1:
        if (parameter == 0) {
            IgiEvnt_ReleaseStdBtn(zd);
        }
        return 0;

    case 2:
        if (g_igiInputEventType == 0x200 || g_igiInputEventType == 0x2000) {
            if (!zones[zd].button.active) {
                Gamemsg_Play(g_igiCantSelfDestructEffect);
                return 0;
            }
            Gamemsg_Play(g_msgSfxButtonClick);
            switch (parameter) {
            case 0:
            case 1:
                IgiEvnt_PressStdBtn(zd);
                return 1;
            case 2:
                if (zones[zd].button.state == 1) {
                    IgiEvnt_ReleaseStdBtn(zd);
                    return 2;
                }
                IgiEvnt_PressStdBtn(zd);
                return 1;
            case 3:
                return 1;
            }
        }
        return 0;

    case 3:
        zones[zd].button.state = 0;
        return 0;
    }

    return 0;
}

} // extern "C"

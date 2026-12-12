// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb73b0, 0xb73d4) (36 bytes).
// Callback registered for zone 0x3a (trails panel top-right tab) by
// IgiEvnt_InitTrailZones (src/igievnt_init_trail_zones.cpp).
//
// External symbol provenance (GOG 2.1.0.46 DKREIGN.EXE):
// - g_igiInputEventType: RVA 0x346fc0 (canonical _g_igiInputEventType, legacy _igi_346fc0)
// - g_igiTrailsTab:      RVA 0x347293 (semantic alias for legacy _igi_347293)
// - g_igiDisplayMode:    RVA 0x343ce0 (canonical _g_igiDisplayMode, legacy _igi_343ce0)
// - IgiEvnt_SetMfdMode:  RVA 0x0ae2f0 (semantic alias for legacy @f_ae2f0@4;
//                        Igievnt.c MFD mode switcher: "Invalid mfd mode [%d]")

extern "C" {
extern int g_igiInputEventType;
extern unsigned char g_igiTrailsTab;
extern int g_igiOrderMode;
unsigned char __fastcall IgiEvnt_SetMfdMode(int mode);

void __fastcall IgiEvnt_OnTrailsTabRight(int eventCode)
{
    if (eventCode == 2 && g_igiInputEventType == 0x200) {
        g_igiTrailsTab = 1;
        IgiEvnt_SetMfdMode(g_igiOrderMode);
    }
}
}

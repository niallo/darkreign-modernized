// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb7380, 0xb73a4) (36 bytes).
// Callback registered for zone 0x39 (trails panel left tab) by IgiEvnt_InitTrailZones (0xbee20).
// Original source spelling and complete ABI remain provisional.

extern "C" {
extern int g_igiInputEventType;      // RVA 0x346fc0 (legacy _igi_346fc0)
extern unsigned char g_igiTrailsTab; // RVA 0x347293 (legacy _igi_347293; 0 = left tab, 1 = right tab)
extern int g_igiOrderMode;         // RVA 0x343ce0 (legacy _igi_343ce0)

unsigned char __fastcall IgiEvnt_SetMfdMode(int mode); // RVA 0xae2f0 (legacy @f_ae2f0@4; "Invalid mfd mode [%d]")

void __fastcall IgiEvnt_OnTrailsTabLeft(int eventCode)
{
    if (eventCode == 2 && g_igiInputEventType == 0x200) {
        g_igiTrailsTab = 0;
        IgiEvnt_SetMfdMode(g_igiOrderMode);
    }
}
}

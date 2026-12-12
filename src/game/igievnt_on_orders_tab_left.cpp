// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb6da0, 0xb6dc4) (36 bytes).
// Callback registered for Orders panel left tab zone 0x2d by IgiEvnt_InitOrderZones (RVA 0xbec20).
// Original source spelling and complete ABI remain provisional; semantic aliases record retail RVAs.

extern "C" {
extern int g_igiInputEventType;            // RVA 0x346fc0 (legacy _igi_346fc0)
extern unsigned char g_igiOrdersTab;       // RVA 0x347168 (legacy _igi_347168)
extern int g_igiOrderMode;               // RVA 0x343ce0 (legacy _igi_343ce0)
unsigned char __fastcall IgiEvnt_SetMfdMode(int mode); // RVA 0xae2f0 (legacy @f_ae2f0@4)

void __fastcall IgiEvnt_OnOrdersTabLeft(int eventCode)
{
    if (eventCode == 2 && g_igiInputEventType == 0x200) {
        g_igiOrdersTab = 0;
        IgiEvnt_SetMfdMode(g_igiOrderMode);
    }
}
}

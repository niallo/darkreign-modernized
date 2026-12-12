// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb6dd0, 0xb6df4) (36 bytes).
// Callback registered for Orders panel right tab zone (0x2e) by IgiEvnt_InitOrderZones.
// Semantic alias provenance:
//   g_igiOrdersTab     -> RVA 0x347168 (legacy _igi_347168)
//   IgiEvnt_SetMfdMode -> RVA 0xae2f0  (legacy @f_ae2f0@4)

extern "C" {
extern int g_igiInputEventType;
extern unsigned char g_igiOrdersTab;
extern int g_igiOrderMode;
unsigned char __fastcall IgiEvnt_SetMfdMode(int mode);

void __fastcall IgiEvnt_OnOrdersTabRight(int eventCode)
{
    if (eventCode == 2 && g_igiInputEventType == 0x200) {
        g_igiOrdersTab = 1;
        IgiEvnt_SetMfdMode(g_igiOrderMode);
    }
}
}

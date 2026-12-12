// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xaec50, 0xaec58).
// Slider callback writing scroll speed to g_igiScrollSpeed (RVA 0x347068).
extern "C" {
extern unsigned short g_igiScrollSpeed;

void __fastcall IgiEvnt_ApplyScrollSpeed(unsigned short speed)
{
    g_igiScrollSpeed = speed;
}
}

// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x33e50 (20 bytes)
// Existing binding: @Sound_GetCdVolume@0

extern "C" {
    extern void *g_soundRedbook;
    __declspec(dllimport) int __stdcall AIL_redbook_volume(void *redbook);
}

extern "C" int __fastcall Sound_GetCdVolume(void) {
    if (g_soundRedbook != 0) {
        return AIL_redbook_volume(g_soundRedbook);
    }
    return 0;
}

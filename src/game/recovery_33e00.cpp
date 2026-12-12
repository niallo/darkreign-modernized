// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x33e00 (20 bytes)
// Provisional symbol: @provisional_cd_track_count@0

extern "C" {
    extern void *g_soundRedbook;
    __declspec(dllimport) unsigned int __stdcall AIL_redbook_tracks(void *redbook);
}

extern "C" unsigned int __fastcall Sound_GetCdTrackCount(void) {
    if (g_soundRedbook != 0) {
        return AIL_redbook_tracks(g_soundRedbook);
    }
    return 0;
}

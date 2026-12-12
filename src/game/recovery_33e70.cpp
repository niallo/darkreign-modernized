// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x33e70 (17 bytes)
// Provisional symbol: @sub_33e70@4

extern "C" {
    extern unsigned int g_soundFirstCdTrack;
}

extern "C" void __fastcall Sound_SetFirstCdTrack(unsigned int track) {
    if (track <= 1) {
        track = 1;
    }
    g_soundFirstCdTrack = track;
}

// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x33dd0 (18 bytes)
// Provisional symbol: provisional_sub_33dd0

extern "C" {
    extern unsigned char g_soundInitialized;
    extern void *g_soundDriver;
}

extern "C" void *__fastcall Sound_GetDriver(void) {
    if (!g_soundInitialized) {
        return 0;
    }
    return g_soundDriver;
}

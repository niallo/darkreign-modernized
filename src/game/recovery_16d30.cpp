// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x16d30 (79 bytes)
// Provisional symbol: @provisional_sub_16d30@0

extern "C" {
    extern int g_igiInitialized;
    extern const char *g_igiTextLookupKeys[58];
    extern const char *g_igiTextEntries[58];

    const char *__fastcall Text_LookUp(const char *key, int flags, const char *fallback);
    void __fastcall Igi_InitSession(void);
    void __fastcall IgiZone_ResetAll(void);
    void __fastcall provisional_sub_32280(void);
    void __fastcall IgiEvnt_CreateListBoxes(void);
}

extern "C" void __fastcall IgiInit_Open(void) {
    if (g_igiInitialized == 1) {
        return;
    }

    g_igiInitialized = 1;

    for (int i = 0; i < 58; ++i) {
        g_igiTextEntries[i] = Text_LookUp(g_igiTextLookupKeys[i], 1, g_igiTextLookupKeys[i]);
    }

    Igi_InitSession();
    IgiZone_ResetAll();
    provisional_sub_32280();
    IgiEvnt_CreateListBoxes();
}

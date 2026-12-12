/*
 * Recovery of 0x33db0 (28 B, [0x33db0, 0x33dcc))
 * Legacy queue symbol: provisional_sub_33db0
 */

extern "C" {
    extern unsigned char g_soundDigitalActive;
    extern void *g_soundDriver;
    __declspec(dllimport) int __stdcall AIL_digital_master_volume(void *driver);
}

extern "C" int __fastcall Sound_GetDigitalMasterVolume(void) {
    if (g_soundDigitalActive != 0) {
        return AIL_digital_master_volume(g_soundDriver);
    }
    return 0;
}

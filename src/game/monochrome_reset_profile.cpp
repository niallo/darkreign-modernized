// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x32e20, 0x32e68) (72 bytes)
// Legacy queue symbol: @provisional_sub_32e20@0 (rename to @Monochrome_ResetProfile@0)
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Context:
// - Immediately precedes Monochrome_ReportProfile (RVA 0x32e70, src/sound_32e70.cpp).
// - Called from RVA 0xe4af when g_monochromeActive (RVA 0x1d183c) is non-zero.
// - Resets the 100-entry profiler statistics arrays (setting min values to 0xffffffff).

#include <string.h>

extern "C" {
extern unsigned int g_profileSampleCount[100]; // RVA 0x2180e8
extern unsigned int g_profileMaxValue[100];    // RVA 0x218278
extern unsigned int g_profileMinValue[100];    // RVA 0x218408
extern unsigned int g_profileTotalValue[100];  // RVA 0x218598
extern unsigned int g_profileSpikeValue[100];  // RVA 0x218728

void __fastcall Monochrome_ResetProfile(void) {
    memset(g_profileTotalValue, 0, sizeof(g_profileTotalValue));
    memset(g_profileSampleCount, 0, sizeof(g_profileSampleCount));
    memset(g_profileMinValue, 0xff, sizeof(g_profileMinValue));
    memset(g_profileMaxValue, 0, sizeof(g_profileMaxValue));
    memset(g_profileSpikeValue, 0, sizeof(g_profileSpikeValue));
}
}

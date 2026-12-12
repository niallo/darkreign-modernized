extern "C" {
extern unsigned char g_paletteEffectRgb0[256];
extern unsigned char g_paletteEffectRgb1[256];
extern unsigned char g_paletteEffectRgb2[256];
extern unsigned char g_paletteRgb555[0x8000];
extern unsigned char g_paletteRemaps[25 * 256];
extern const double g_paletteIntensityCenter;
extern const double g_paletteEffectWeight04;
extern const double g_paletteEffectWeight02;
extern const double g_paletteEffectScale025;
extern const double g_paletteEffectScale05;
}

extern "C" void __fastcall Palette_BuildColorEffects() {
    for (int i = 0; i < 256; ++i) {
        double c0 = static_cast<double>(static_cast<unsigned int>(g_paletteEffectRgb0[i]));
        double c1 = static_cast<double>(static_cast<unsigned int>(g_paletteEffectRgb1[i]));
        double c2 = static_cast<double>(static_cast<unsigned int>(g_paletteEffectRgb2[i]));

        g_paletteRemaps[9 * 256 + i] =
            static_cast<unsigned char>(static_cast<int>(
                (c0 * g_paletteEffectWeight04 + c1 * g_paletteEffectWeight04 +
                 c2 * g_paletteEffectWeight02) * g_paletteEffectScale025));

        int mono = static_cast<int>(c0 + c2 + c1) / 6;
        g_paletteRemaps[10 * 256 + i] = g_paletteRgb555[mono << 10];
        g_paletteRemaps[12 * 256 + i] = g_paletteRgb555[mono << 5];
        g_paletteRemaps[11 * 256 + i] = g_paletteRgb555[mono];
        g_paletteRemaps[13 * 256 + i] = g_paletteRgb555[(mono << 5) | mono];
        g_paletteRemaps[14 * 256 + i] = g_paletteRgb555[(mono << 10) | mono];
        g_paletteRemaps[15 * 256 + i] = g_paletteRgb555[(mono << 10) | (mono << 5)];

        int b0 = static_cast<int>((c0 * g_paletteEffectScale05 + g_paletteIntensityCenter) * g_paletteEffectScale05);
        int b2 = static_cast<int>((c2 * g_paletteEffectScale05 + g_paletteIntensityCenter) * g_paletteEffectScale05);
        int b1 = static_cast<int>((c1 * g_paletteEffectScale05 + g_paletteIntensityCenter) * g_paletteEffectScale05);
        g_paletteRemaps[16 * 256 + i] = g_paletteRgb555[(b0 << 10) | (b2 << 5) | b1];

        g_paletteRemaps[8 * 256 + i] = static_cast<unsigned char>(i);
    }
}

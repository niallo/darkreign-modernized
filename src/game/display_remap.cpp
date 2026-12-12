extern "C" {
extern unsigned char g_paletteRemaps[];
int g_playerPaletteOrder[9] = {2, 1, 4, 3, 5, 6, 7, 0, 2};
}

extern "C" void __fastcall Palette_BuildPlayerRemaps() {
    int *entry = g_playerPaletteOrder;
    unsigned offset = 0;
    do {
        unsigned shade = *entry;
        for (int index = 0; index < 256; ++index) {
            if (index >= 32 && index <= 41)
                g_paletteRemaps[offset + index] = index + shade * 8;
            else
                g_paletteRemaps[offset + index] = static_cast<unsigned>(index);
        }
        offset += 256;
    } while (++entry < g_playerPaletteOrder + 9);
}

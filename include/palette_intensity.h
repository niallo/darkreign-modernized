#pragma once

struct PaletteIntensityTable {
    unsigned char values[128 * 256];
};

extern "C" PaletteIntensityTable g_paletteIntensity;

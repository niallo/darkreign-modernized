#include "palette_intensity.h"

extern "C" {

// Palette builders fill these buffers after loading the current tileset.
// Raster routines use the low address byte as a color index.
alignas(256) unsigned char g_paletteRemaps[25 * 256] = {};
alignas(256) unsigned char g_paletteShadeBytes[256 * 256] = {};
alignas(256) unsigned char g_paletteBlend1[256 * 256] = {};
alignas(256) unsigned char g_paletteBlend2[256 * 256] = {};
alignas(256) unsigned char g_paletteRgb555[32 * 32 * 32] = {};

alignas(256) unsigned char g_paletteBlend0[256 * 256] = {};
alignas(256) unsigned char g_paletteBaseRgb0[256] = {};
alignas(256) unsigned char g_paletteBaseRgb1[256] = {};
alignas(256) unsigned char g_paletteBaseRgb2[256] = {};
alignas(256) unsigned char g_paletteEffectRgb0[256] = {};
alignas(256) unsigned char g_paletteEffectRgb1[256] = {};
alignas(256) unsigned char g_paletteEffectRgb2[256] = {};
alignas(256) PaletteIntensityTable g_paletteIntensity = {};
alignas(256) int g_paletteDivisionTable[8192] = {};

} // extern "C"

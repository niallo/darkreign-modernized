#include <stdint.h>
#include "tile_raster.h"

// Recovered from GOG 2.1.0.46 DKREIGN.EXE .text RVA 0xd817a (105 B,
// [0xd817a, 0xd81e3), bound symbol _Tile_BlendTagColors).
// Retail body is hand-written MASM (ENTER 0,0 / LEAVE / RET; 5 __cdecl
// arguments), called at RVA 0x19420 in Tile_GetCornerColor (0x19310) to
// blend four weighted palette indices via g_paletteBlend0 (0x398100) and
// map the resulting RGB555 sum through g_paletteRgb555 (0x390100).
extern "C" unsigned int __cdecl Tile_BlendTagColors(
    const unsigned char *weights,
    unsigned int color0,
    unsigned int color1,
    unsigned int color2,
    unsigned int color3)
{
    const uint32_t *blend = (const uint32_t *)g_paletteBlend0;
    uint32_t idx0 = (color0 & 0xffff00ffUL) | ((uint32_t)weights[0] << 8);
    uint32_t idx1 = (color1 & 0xffff00ffUL) | ((uint32_t)weights[1] << 8);
    uint32_t idx2 = (color2 & 0xffff00ffUL) | ((uint32_t)weights[2] << 8);
    uint32_t idx3 = (color3 & 0xffff00ffUL) | ((uint32_t)weights[3] << 8);
    uint32_t sum = blend[idx0] + blend[idx1] + blend[idx2] + blend[idx3];
    uint32_t rgb555 = ((sum >> 5) & 0x7c1fUL) | ((sum & 0xf8000000UL) >> 22);
    return (unsigned int)g_paletteRgb555[rgb555];
}

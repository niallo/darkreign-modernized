#ifndef DR_TILE_RASTER_H
#define DR_TILE_RASTER_H

// Shared tile palette-blend raster declarations recovered from GOG 2.1.0.46
// DKREIGN.EXE (SLIB_DAT palette tables and Tile_RasterPaletteCase1/Case2).
//
// Additive header: existing anchors (src/tile_raster_palette_case1.cpp,
// src/palstuff.cpp, src/palstuff_save.cpp) remain untouched to preserve
// pinned VC4.2 object digests.

#ifdef __cplusplus
extern "C" {
#endif

// SLIB_DAT RVA 0x390100 (32768 bytes): RGB555 -> 8-bit palette lookup table.
extern unsigned char g_paletteRgb555[0x8000];

// SLIB_DAT RVA 0x398100 (65536 bytes): 256x256 palette-weight blend table
// indexed as 32-bit packed RGB words via ((weight << 8) | srcPixel).
extern unsigned char g_paletteBlend0[0x10000];

// RVA 0xd7de4 (180 B, [0xd7de4, 0xd7e98)): 24x24 (1:1) palette-blend (weights at
// +0x000, +0x240, +0x480, +0x6c0) directly into a 24x24 (0x240-byte)
// destination tile. Called at RVA 0x1923c with 6 __cdecl stack arguments.
void __cdecl Tile_RasterPaletteCase0(
    unsigned char *dst,
    const unsigned char *weights,
    const unsigned char *src0,
    const unsigned char *src1,
    const unsigned char *src2,
    const unsigned char *src3);

// RVA 0xd7e98 (233 B, [0xd7e98, 0xd7f81)): 12x12 palette-blend + 2x2 upscale
// into a 24x24 (0x240-byte) destination tile.
void __cdecl Tile_RasterPaletteCase1(
    unsigned char *dst,
    const unsigned char *weights,
    const unsigned char *src0,
    const unsigned char *src1,
    const unsigned char *src2,
    const unsigned char *src3);

// RVA 0xd7f81 (227 B, [0xd7f81, 0xd8064)): 6x6 palette-blend (weights at
// +0x00, +0x24, +0x48, +0x6c) + 4x4 upscale into a 24x24 (0x240-byte)
// destination tile. Called at RVA 0x192ae with 6 __cdecl stack arguments.
void __cdecl Tile_RasterPaletteCase2(
    unsigned char *dst,
    const unsigned char *weights,
    const unsigned char *src0,
    const unsigned char *src1,
    const unsigned char *src2,
    const unsigned char *src3);

#ifdef __cplusplus
}
#endif

#endif // DR_TILE_RASTER_H

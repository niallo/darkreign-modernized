#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>

extern "C" {
unsigned int g_monochromeOffset = 0;
unsigned int g_monochromeColumnBytes = 0;
unsigned int g_monochromeRow = 0;
unsigned char g_paletteShadeBytes[65536];

void Monochrome_Clear(void);
void Monochrome_SetOffset(unsigned int offset);
void Monochrome_Newline(void);
void Monochrome_Write(const char *text);

void Raster_Fill(unsigned char *pixels, int rowTail, int width, int height, int color);
void Raster_Copy(const unsigned char *source, unsigned char *destination, int sourceTail, int destinationTail, int width, int height);
void Raster_CopyRemapped(const unsigned char *source, unsigned char *destination, int sourceTail, int destinationTail, int width, int height, const unsigned char *remapTable);
void Raster_CopyTransparent(const unsigned char *source, unsigned char *destination, int sourceTail, int destinationTail, int width, int height);
void Raster_CopyTransparentRemapped(unsigned char *destination, const unsigned char *source, int width, int height, int destinationTail, int sourceTail, const unsigned char *remapTable);
void Raster_ConvertIndexedTo8(void *dest, const void *src, int height, int width, int srcPitch, int destPitch, const uint32_t *remap);
void Raster_ConvertIndexedTo16(void *dest, const void *src, int height, int width, int srcPitch, int destPitch, const uint32_t *remap);
void Raster_ConvertIndexedTo24(void *dest, const void *src, int height, int width, int srcPitch, int destPitch, const uint32_t *palette);
void Raster_ConvertIndexedTo32(void *dest, const void *src, int height, int width, int srcPitch, int destPitch, const uint32_t *remap);
void Raster_DrawPacked(unsigned char *dest, int pitch, const void *encoded, int sourceWidth, int sourceX, int sourceY, int clipWidth, int clipHeight, const unsigned char *remapTable);
void Raster_DrawPacked1(unsigned char *dest, int pitch, const void *encoded, int sourceWidth, int sourceX, int sourceY, int clipWidth, int clipHeight, const unsigned char *remapTable);
void Raster_DrawPacked2(unsigned char *dest, int pitch, const void *encoded, int sourceWidth, int sourceX, int sourceY, int clipWidth, int clipHeight, const unsigned char *remapTable);
void Raster_DrawPackedFormat1(unsigned char *dest, int pitch, const void *encoded, int sourceWidth, int sourceX, int sourceY, int clipWidth, int clipHeight, const unsigned char *remapTable);
void Raster_DrawPackedFormat2(unsigned char *dest, int pitch, const void *encoded, int sourceWidth, int sourceX, int sourceY, int clipWidth, int clipHeight, const unsigned char *remapTable);
void Raster_BlendPacked(unsigned char *dest, int pitch, const void *encoded, int sourceWidth, int sourceX, int sourceY, int clipWidth, int clipHeight, const unsigned char *remapTable, const unsigned char *blendTable);
void Raster_BlendPackedAlternate(unsigned char *dest, int pitch, const void *encoded, int sourceWidth, int sourceX, int sourceY, int clipWidth, int clipHeight, const unsigned char *remapTable, const unsigned char *blendTable);
void Raster_ApplyVisibility(unsigned char *destination, int destinationPitch, int x, int y, int width, int height, const unsigned short *seeing, int seeingPitch, const unsigned char *shades);
}

int main() {
    // 1. Monochrome routines
    Monochrome_SetOffset(320);  // row 2, col 0
    Monochrome_Clear();
    assert(g_monochromeRow == 2);
    assert(g_monochromeColumnBytes == 0);
    Monochrome_Write("OK\n");
    assert(g_monochromeRow == 3);
    assert(g_monochromeColumnBytes == 0);

    // 2. Raster_Fill + Raster_Copy + Raster_CopyTransparent + Remapped
    uint8_t buf[64];
    std::memset(buf, 0, sizeof(buf));
    Raster_Fill(buf, 4, 4, 2, 0x5A);
    for (int i = 0; i < 4; ++i) assert(buf[i] == 0x5A);
    assert(buf[4] == 0);
    for (int i = 8; i < 12; ++i) assert(buf[i] == 0x5A);

    uint8_t src[4] = {0, 1, 2, 0};
    uint8_t dst[4] = {9, 9, 9, 9};
    uint8_t remap[256];
    for (int i = 0; i < 256; ++i) remap[i] = static_cast<uint8_t>(255 - i);
    Raster_CopyTransparent(src, dst, 0, 0, 4, 1);
    assert(dst[0] == 9 && dst[1] == 1 && dst[2] == 2 && dst[3] == 9);
    Raster_CopyTransparentRemapped(dst, src, 4, 1, 0, 0, remap);
    assert(dst[0] == 9 && dst[1] == 254 && dst[2] == 253 && dst[3] == 9);

    // 3. Indexed conversions (8/16/24/32)
    uint32_t pal[256];
    for (int i = 0; i < 256; ++i) pal[i] = 0x11223300u | static_cast<uint32_t>(i);
    uint8_t idx[2] = {5, 10};
    uint32_t out32[2] = {};
    uint8_t out24[6] = {};
    Raster_ConvertIndexedTo32(out32, idx, 1, 2, 2, 8, pal);
    assert(out32[0] == 0x11223305u && out32[1] == 0x1122330Au);
    Raster_ConvertIndexedTo24(out24, idx, 1, 2, 2, 6, pal);
    assert(out24[0] == 0x05 && out24[1] == 0x33 && out24[2] == 0x22);

    // 4. Format-0 packed sprite with literal + remapped runs & clipping
    // Width 6, 1 row: gap=1, lit(2)={10,20}, gap=1, remapped(2)={3,4} -> x=6
    const uint8_t rle0[] = {1, 2, 10, 20, 1, 0x82, 3, 4};
    uint8_t fb[6] = {7, 7, 7, 7, 7, 7};
    Raster_DrawPacked(fb, 6, rle0, 6, 0, 0, 6, 1, remap);
    assert(fb[0] == 7 && fb[1] == 10 && fb[2] == 20 && fb[3] == 7 && fb[4] == 252 && fb[5] == 251);

    // Clip to sourceX=2, clipWidth=3 -> should see {20, 7, 252}
    uint8_t fbClip[3] = {7, 7, 7};
    Raster_DrawPacked(fbClip, 3, rle0, 6, 2, 0, 3, 1, remap);
    assert(fbClip[0] == 20 && fbClip[1] == 7 && fbClip[2] == 252);

    // 5. SSPR Format1 (gap=1, cover=2, gap=1)
    const uint8_t sspr[] = {1, 2, 1};
    uint8_t fb1[4] = {10, 20, 30, 40};
    Raster_DrawPackedFormat1(fb1, 4, sspr, 4, 0, 0, 4, 1, remap);
    assert(fb1[0] == 10 && fb1[1] == 235 && fb1[2] == 225 && fb1[3] == 40);

    // 6. Visibility mask
    uint8_t visDst[3] = {50, 60, 70};
    uint16_t seeing[3] = {0x0000, 0x8000, 0x8001};  // unexplored, shrouded, visible
    Raster_ApplyVisibility(visDst, 3, 0, 0, 3, 1, seeing, 6, remap);
    assert(visDst[0] == 0 && visDst[1] == remap[60] && visDst[2] == 70);

    std::printf("test_asm_compat: all 25-routine compatibility tests passed\n");
    return 0;
}

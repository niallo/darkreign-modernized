// GOG 2.1.0.46 DKREIGN.EXE decoded [0xd71a8, 0xd71fb) (83 bytes).
// Retail body is hand-written assembly (ENTER 0,0 / LEAVE) that shades a
// rectangular destination region using a source intensity mask, a 256-byte
// shade lookup table, and the 256-row palette remap table at _g_paletteRemaps.
// Existing binding symbol: _Raster_BlitShaded.

extern "C" {
extern unsigned char g_paletteRemaps[]; // SLIB_DAT RVA 0x36a000 (_g_paletteRemaps)
}

extern "C" void __cdecl Raster_BlitShaded(
    const unsigned char *src,
    unsigned char *dst,
    int width,
    int height,
    int srcSkip,
    int dstSkip,
    const unsigned char *shadeLut)
{
    int rows = height;
    do {
        int cols = width;
        unsigned char srcVal = *src++;
        while (--cols != 0) {
            unsigned char shadeRow = shadeLut[srcVal];
            srcVal = *src++;
            unsigned char dstVal = *dst;
            *dst++ = g_paletteRemaps[((unsigned)shadeRow << 8) | dstVal];
        }
        {
            unsigned char shadeRow = shadeLut[srcVal];
            unsigned char dstVal = *dst;
            *dst++ = g_paletteRemaps[((unsigned)shadeRow << 8) | dstVal];
        }
        src += srcSkip;
        dst += dstSkip;
    } while (--rows != 0);
}

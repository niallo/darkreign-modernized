/*
 * RVA 0xd71fb (115 B), profile vc42-squad
 * Existing binding symbol: _Raster_Horizontal
 * Retail body is hand-written x86 assembly (enter 0,0 / leave / ret) filling
 * a horizontal span of `length` bytes at `dst` with `color`.
 */

extern "C" void __cdecl Raster_Horizontal(unsigned char *dst, unsigned int length, unsigned char color)
{
    unsigned int i;

    for (i = 0; i < length; ++i) {
        dst[i] = color;
    }
}

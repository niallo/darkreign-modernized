/*
 * RVA 0xd7292 (31 B), profile vc42-squad
 * Existing binding symbol: _Raster_Vertical
 * Retail body is hand-written x86 assembly (enter 0,0 / leave / ret) filling
 * a vertical column of `length` pixels at `dst` with `stride` and `color`.
 */

extern "C" void __cdecl Raster_Vertical(unsigned char *dst, int stride, int length, unsigned char color)
{
    unsigned int count = (unsigned int)length;

    while (count != 0) {
        *dst = color;
        dst += stride;
        --count;
    }
}

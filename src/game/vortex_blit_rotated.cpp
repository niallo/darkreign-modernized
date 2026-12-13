// Reconstruction of retail routine at RVA [0xd6a50, 0xd6b12) (194 bytes),
// _Vortex_BlitRotated.
//
// Called via __cdecl from @Vortex_DrawSingle@8 (RVA 0x8cef0, call site 0x8d173)
// with 10 dword arguments:
//   (dst, src, uStart, vStart, du, dv, yMin, yMax, xMin, xMax).
//
// Retail code at 0xd6a50..0xd6b12 is a hand-assembled 256x256 rotated
// translucent bitmap blitter (enter 0x10, 0; push eax..edi; ...; pop edi..eax;
// leave; ret) that steps 16.16 fixed-point texture coordinates (u, v) across a
// 640-byte-stride 8-bit destination buffer, clipping each sample to
// [0, 255] x [0, 255] and blending via g_paletteShadeBytes (RVA 0x36c000).

#include "graph_draw.h"
extern "C" {
extern unsigned char g_paletteShadeBytes[]; // RVA 0x36c000 (SLIB_DAT)

void __cdecl Vortex_BlitRotated(
    unsigned char *dst,
    const unsigned char *src,
    int uStart,
    int vStart,
    int du,
    int dv,
    int yMin,
    int yMax,
    int xMin,
    int xMax)
{
    const int pitch = Graph_GetDrawBitmap()->width;
    int rowCount = yMax - yMin;
    int colCount = xMax - xMin;

    uStart += xMin * du;
    vStart += xMin * dv;

    do {
        int uCur = uStart;
        int vCur = vStart;
        int col = colCount;

        dst += xMin;

        do {
            int uTex = uCur >> 16;
            int vTex = vCur >> 16;

            if (((unsigned int)uTex < 256U) && ((unsigned int)vTex < 256U)) {
                unsigned int dstPixel = *dst;
                unsigned int srcPixel = src[(vTex << 8) | uTex];
                *dst = g_paletteShadeBytes[(srcPixel << 8) | dstPixel];
            }

            dst++;
            uCur += du;
            vCur += dv;
            col--;
        } while (col != 0);

        dst += pitch - xMax;
        uStart -= dv;
        vStart += du;
        rowCount--;
    } while (rowCount != 0);
}
}

#include "dr_types.h"
// Retail RVA: 0xd700f (251 bytes, [0xd700f, 0xd710a))
// Retail symbol: _Raster_DrawFogBuffer
// Caller: 0x4a0120 (__cdecl, 8 arguments, add esp, 0x20)
//
// Retail implementation is hand-written x86 assembly using a 4-entry jump table
// at 0x4d710a for the 2-bit RLE fog mode (bits 6..7 of each RLE byte):
//   0, 3: transparent (skip runLen pixels)
//   1:    checkerboard-dithered black (zero every pixel where (ditherPhase + addr) & 1 != 0)
//   2:    solid black (zero runLen pixels)
// Lower 6 bits (bits 0..5) encode the run length; consecutive bytes with the same
// 2-bit mode are coalesced before drawing.

extern "C" void __cdecl Raster_DrawFogBuffer(
    unsigned char *dest,
    const unsigned char *src,
    int skipX,
    int width,
    int height,
    int destStride,
    int srcStride,
    int ditherPhase)
{
    do {
        const unsigned char *rowSrc = src;
        int remainingWidth = width;
        int skip = skipX;

        unsigned char token;
        do {
            token = *rowSrc++;
            skip -= (int)(token & 0x3fu);
        } while (skip >= 0);

        int runLen = -skip;
        unsigned int mode = (unsigned int)(token & 0xc0u);

        for (;;) {
            for (;;) {
                unsigned char nextToken = *rowSrc++;
                unsigned int nextMode = (unsigned int)(nextToken & 0xc0u);
                int nextLen = (int)(nextToken & 0x3fu);
                if (nextMode != mode) {
                    break;
                }
                runLen += nextLen;
            }

            remainingWidth -= runLen;
            if (remainingWidth < 0) {
                runLen += remainingWidth;
            }

            switch (mode >> 6) {
            case 0:
            case 3:
                dest += runLen;
                break;

            case 1:
                if ((((dr_uptr)ditherPhase + (dr_uptr)dest) & 1u) == 0u) {
                    dest++;
                    runLen--;
                }
                if (runLen != 0) {
                    do {
                        *dest = 0;
                        dest += 2;
                        runLen -= 2;
                    } while (runLen > 0);
                    dest += runLen;
                }
                break;

            case 2:
                while (runLen > 0) {
                    *dest++ = 0;
                    runLen--;
                }
                break;
            }

            if (remainingWidth <= 0) {
                break;
            }

            token = rowSrc[-1];
            mode = (unsigned int)(token & 0xc0u);
            runLen = (int)(token & 0x3fu);
        }

        src += srcStride;
        dest += destStride;
        ditherPhase++;
    } while (--height != 0);
}

// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0xd8846, 0xd88b0) (106 bytes).
// Provisional inventory handle: sub_d8846.
// Caller: 0x9de43 (passes 12 DWORD __cdecl arguments and cleans 0x30 bytes).
//
// Hand-assembled __cdecl 8-bit clipped step-line rasterizer (decreasing X and
// decreasing Y octant). Starting at (startX, startY) with rowPtr pointing to
// the start of row startY (surfaceBase + startY * rowPitch), advances X
// downward by 1 per step and consumes one byte from stepTable per step; when
// the step byte is non-zero, also steps Y downward by 1 and subtracts rowPitch
// from rowPtr. Pixels with x >= clipMaxX or y >= clipMaxY are skipped without
// writing until the cursor enters x < clipMaxX && y < clipMaxY, after which
// pixels are written while x >= minX && y >= minY.
//
// clipMinX ([ebp+0x24]) and clipMinY ([ebp+0x28]) are part of the shared
// 12-argument clipped step-line ABI (used by sibling octants such as 0xd88b0)
// and are unused in this decreasing-X/decreasing-Y variant because minX and
// minY already incorporate the lower clip bounds.

extern "C" void __cdecl Raster_DrawClippedStepLineX(
    unsigned char *rowPtr,
    int rowPitch,
    const unsigned char *stepTable,
    int minX,
    int minY,
    int startX,
    int startY,
    int clipMinX,
    int clipMinY,
    int clipMaxX,
    int clipMaxY,
    unsigned int color)
{
    int x = startX;
    int y = startY;
    unsigned char pixel = (unsigned char)color;

    (void)clipMinX;
    (void)clipMinY;

    while (x >= minX && y >= minY && (x >= clipMaxX || y >= clipMaxY)) {
        --x;
        if (*stepTable++ != 0) {
            --y;
            rowPtr -= rowPitch;
        }
    }

    while (y >= minY && x >= minX) {
        rowPtr[x] = pixel;
        --x;
        if (*stepTable++ != 0) {
            --y;
            rowPtr -= rowPitch;
        }
    }
}

// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0xd88b0, 0xd891a) (106 bytes).
// Existing binding: _Raster_DrawCircleOctantTopLeftX (RVA 0xd88b0).
// Caller: Graph_DrawCircleOutline at 0x9dec0 (passes 12 DWORD __cdecl arguments
// and cleans 0x30 bytes).
//
// Hand-assembled __cdecl 8-bit clipped circle-octant step-line rasterizer
// (decreasing X, increasing Y octant). Starting at (startX, startY) with rowPtr
// pointing to the start of row startY (surfaceBase + startY * rowPitch), skips
// pixels while x >= minX && y <= maxY && (x >= clipRight || y < clipTop) without
// writing, decrementing x by 1 and consuming one byte from stepTable per step;
// when the step byte is non-zero, also increments y by 1 and adds rowPitch to
// rowPtr. Once inside the clip region (or after exiting the skip loop), writes
// (unsigned char)color to rowPtr[x] while y <= maxY && x >= minX, stepping x, y,
// rowPtr, and stepTable in the same way after each pixel write.
//
// clipLeft ([ebp+0x24]) and clipBottom ([ebp+0x30]) are part of the shared
// 12-argument clipped circle-octant ABI and are unused in this octant because
// minX and maxY already incorporate clipLeft and clipBottom - 1.

extern "C" void __cdecl Raster_DrawCircleOctantTopLeftX(
    unsigned char *rowPtr,
    int rowPitch,
    const unsigned char *stepTable,
    int minX,
    int startY,
    int startX,
    int maxY,
    int clipLeft,
    int clipTop,
    int clipRight,
    int clipBottom,
    int color)
{
    int x = startX;
    int y = startY;
    unsigned char pixel = (unsigned char)color;

    (void)clipLeft;
    (void)clipBottom;

    while (x >= minX && y <= maxY && (x >= clipRight || y < clipTop)) {
        --x;
        if (*stepTable++ != 0) {
            ++y;
            rowPtr += rowPitch;
        }
    }

    while (y <= maxY && x >= minX) {
        rowPtr[x] = pixel;
        --x;
        if (*stepTable++ != 0) {
            ++y;
            rowPtr += rowPitch;
        }
    }
}

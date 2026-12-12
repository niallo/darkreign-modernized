// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0xd875c, 0xd87d1) (117 bytes).
// Existing binding: _Raster_DrawCircleOctantBottomRightX (RVA 0xd875c).
// Caller: Graph_DrawCircle at 0x9dd4d (passes 12 DWORD __cdecl arguments and cleans 0x30 bytes).
//
// Hand-assembled __cdecl 8-bit clipped circle-octant step-line rasterizer
// (increasing X, decreasing Y octant). Starting at (startX, startY) with rowPtr
// pointing to the start of row startY (surfaceBase + startY * rowPitch), takes
// one unconditional initial step (consuming one byte from stepTable, decrementing
// y and subtracting rowPitch from rowPtr if non-zero, and incrementing x) so the
// shared bottom-center pixel is not double-drawn with Raster_DrawClippedStepLineX.
//
// Then skips pixels while x <= maxX && y >= minY && (x < clipLeft || y >= clipBottom)
// without writing, advancing x by +1 and conditionally stepping y by -1 and
// rowPtr by -rowPitch for each consumed stepTable byte. Once inside the clip
// region (or after exiting the skip loop), writes (unsigned char)color to
// rowPtr[x] while y >= minY && x <= maxX, stepping x, y, rowPtr, and stepTable
// in the same way after each pixel write.
//
// clipTop ([ebp+0x28]) and clipRight ([ebp+0x2c]) are part of the shared
// 12-argument clipped circle-octant ABI and are unused in this octant because
// minY and maxX already incorporate clipTop and clipRight - 1.

extern "C" void __cdecl Raster_DrawCircleOctantBottomRightX(
    unsigned char *rowPtr,
    int rowPitch,
    const unsigned char *stepTable,
    int startX,
    int minY,
    int maxX,
    int startY,
    int clipLeft,
    int clipTop,
    int clipRight,
    int clipBottom,
    int color)
{
    int x = startX;
    int y = startY;
    unsigned char pixel = (unsigned char)color;

    (void)clipTop;
    (void)clipRight;

    if (*stepTable++ != 0) {
        --y;
        rowPtr -= rowPitch;
    }
    ++x;

    while (x <= maxX && y >= minY && (x < clipLeft || y >= clipBottom)) {
        ++x;
        if (*stepTable++ != 0) {
            --y;
            rowPtr -= rowPitch;
        }
    }

    while (y >= minY && x <= maxX) {
        rowPtr[x] = pixel;
        ++x;
        if (*stepTable++ != 0) {
            --y;
            rowPtr -= rowPitch;
        }
    }
}

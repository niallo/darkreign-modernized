// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0xd89f0, 0xd8a60) (112 bytes).
// Existing binding: _Raster_DrawCircleOctantBottomLeftY (RVA 0xd89f0).
// Caller: Graph_DrawCircle at 0x9e01f (passes 12 DWORD __cdecl arguments and
// cleans 0x30 bytes).
//
// Hand-assembled __cdecl 8-bit clipped circle-octant step-line rasterizer
// (increasing Y, increasing X octant). Starting at (startX, startY) with rowPtr
// pointing to the start of row startY (surfaceBase + startY * rowPitch), takes
// one unconditional initial step (incrementing y, advancing x by the unsigned
// byte read from *stepTable++, and advancing rowPtr by +rowPitch) so the shared
// left-center pixel is not double-drawn with Raster_DrawCircleOctantTopLeftY.
//
// Then skips pixels while x <= maxX && y <= maxY && (x < clipLeft || y < clipTop)
// without writing, incrementing y, advancing x by *stepTable++, and advancing
// rowPtr by +rowPitch on each iteration. Once inside the clip region (or after
// exiting the skip loop), writes (unsigned char)color to rowPtr[x] while
// y <= maxY && x <= maxX, stepping y, x, rowPtr, and stepTable in the same way
// after each pixel write.
//
// clipRight ([ebp+0x2c]) and clipBottom ([ebp+0x30]) are part of the shared
// 12-argument clipped circle-octant ABI and are unused in this octant because
// maxX and maxY already incorporate clipRight - 1 and clipBottom - 1.

extern "C" void __cdecl Raster_DrawCircleOctantBottomLeftY(
    unsigned char *rowPtr,
    int rowPitch,
    const unsigned char *stepTable,
    int startX,
    int startY,
    int maxX,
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

    (void)clipRight;
    (void)clipBottom;

    ++y;
    x += *stepTable++;
    rowPtr += rowPitch;

    while (x <= maxX && y <= maxY && (x < clipLeft || y < clipTop)) {
        ++y;
        x += *stepTable++;
        rowPtr += rowPitch;
    }

    while (y <= maxY && x <= maxX) {
        rowPtr[x] = pixel;
        ++y;
        x += *stepTable++;
        rowPtr += rowPitch;
    }
}

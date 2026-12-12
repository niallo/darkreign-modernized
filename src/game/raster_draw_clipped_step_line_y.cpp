// Retail target: GOG 2.1.0.46 decoded DKREIGN.EXE
// (sha256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Span: RVA [0xd898a, 0xd89f0) (102 bytes), provisional inventory label sub_d898a.
// Semantic name: Raster_DrawClippedStepLineY (descriptive; original spelling unknown).
//
// Retail code uses `enter 0, 0` / `leave` / `ret` (__cdecl, 12 DWORD stack arguments;
// direct call site at RVA 0x9dfac cleans 0x30 bytes) with zero external operands,
// consistent with a hand-assembled clipped 8-bit step-line rasterizer.
// Reconstructed in ordinary C++ with identical __cdecl ABI and clipping/stepping/drawing
// semantics for verified-behavioral admission under docs/admission-policy.md.

extern "C" void __cdecl Raster_DrawClippedStepLineY(
    unsigned char *row_ptr,
    int stride,
    const unsigned char *x_steps,
    int min_x,
    int min_y,
    int x,
    int y,
    int clip_left,
    int clip_top,
    int clip_right,
    int clip_bottom,
    int color)
{
    (void)clip_left;
    (void)clip_top;

    while (x >= min_x && y >= min_y && (x >= clip_right || y >= clip_bottom)) {
        y--;
        x -= *x_steps++;
        row_ptr -= stride;
    }

    while (y >= min_y && x >= min_x) {
        row_ptr[x] = (unsigned char)color;
        y--;
        x -= *x_steps++;
        row_ptr -= stride;
    }
}

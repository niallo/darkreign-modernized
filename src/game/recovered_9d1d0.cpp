// Provisional names. GOG 2.1.0.46 decoded RVAs 0x9d1d0 and 0x9d750.
// Opaque pointer arguments are forwarded only; no reconstructed layout implied.
extern "C" void __fastcall Graph_DrawLine(void *surface, void *clip,
    void *arg3, int x1, int y1, int x2, int y2, int arg8);
extern "C" void __fastcall provisional_rectangle(void *surface, void *clip,
    void *arg3, int x, int y, int width, int height, int arg8)
{
    if (width <= 0 || height <= 0) return;
    Graph_DrawLine(surface, clip, arg3, x, y, x + width - 1, y, arg8);
    if (height > 1) {
        Graph_DrawLine(surface, clip, arg3, x, height + y - 1,
                         x + width - 1, height + y - 1, arg8);
        if (height > 2) {
            int bottom = height + y - 2;
            ++y;
            Graph_DrawLine(surface, clip, arg3, x, y, x, bottom, arg8);
            if (width > 1)
                Graph_DrawLine(surface, clip, arg3, x + width - 1, y, x + width - 1, bottom, arg8);
        }
    }
}

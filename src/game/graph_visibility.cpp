#include "dr_types.h"
#include "graph_draw.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Graph_MarkDirtyRect(GraphDirtyGrid *grid, int x, int y, int width, int height, int state);
void __cdecl Raster_ApplyVisibility(unsigned char *dest, int stride, int x, int y, int width, int height,
    const unsigned short *seeing, int seeingPitch, const unsigned char *shades);

extern const char g_graphVisibilityClipCondition[] = "clip == NULL";
extern const char g_graphVisibilityClipFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphVisibilityBitmapCondition[] = "bitmap";
extern const char g_graphVisibilityBitmapFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphVisibilityPixelsCondition[] = "bitmap->data";
extern const char g_graphVisibilityPixelsFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphVisibilityXCondition[] = "x >= 0";
extern const char g_graphVisibilityXFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphVisibilityYCondition[] = "y >= 0";
extern const char g_graphVisibilityYFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphVisibilityRightCondition[] = "x + x_size <= bitmap->x_size";
extern const char g_graphVisibilityRightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphVisibilityBottomCondition[] = "y + y_size <= bitmap->y_size";
extern const char g_graphVisibilityBottomFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphVisibilityShadesCondition[] = "(((int) shades & 0x000000ff) == 0) && (int) shades";
extern const char g_graphVisibilityShadesFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphVisibilitySeeingCondition[] = "seeing";
extern const char g_graphVisibilitySeeingFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
}

extern "C" void __fastcall Graph_ApplyVisibility(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, int width, int height,
    const unsigned short *seeing, int seeingPitch, const unsigned char *shades) {
    if (clip)
        Game_Assert(2471, g_graphVisibilityClipFile, g_graphVisibilityClipCondition);
    if (!bitmap)
        Game_Assert(2472, g_graphVisibilityBitmapFile, g_graphVisibilityBitmapCondition);
    if (!bitmap->pixels)
        Game_Assert(2473, g_graphVisibilityPixelsFile, g_graphVisibilityPixelsCondition);
    if (x < 0)
        Game_Assert(2474, g_graphVisibilityXFile, g_graphVisibilityXCondition);
    if (y < 0)
        Game_Assert(2475, g_graphVisibilityYFile, g_graphVisibilityYCondition);
    if (x + width > bitmap->width)
        Game_Assert(2476, g_graphVisibilityRightFile, g_graphVisibilityRightCondition);
    if (y + height > bitmap->height)
        Game_Assert(2477, g_graphVisibilityBottomFile, g_graphVisibilityBottomCondition);
    unsigned shadeAddress = reinterpret_cast<dr_uptr>(shades);
    if ((shadeAddress & 255) || !shadeAddress)
        Game_Assert(2478, g_graphVisibilityShadesFile, g_graphVisibilityShadesCondition);
    if (!seeing)
        Game_Assert(2479, g_graphVisibilitySeeingFile, g_graphVisibilitySeeingCondition);

    Raster_ApplyVisibility(bitmap->pixels, bitmap->width, x, y, width, height, seeing, seeingPitch, shades);
    if (grid)
        Graph_MarkDirtyRect(grid, x, y, width, height, 2);
}

extern "C" {
extern unsigned char g_paletteBlend1[];
extern unsigned char g_paletteBlend2[];
extern unsigned char g_paletteRgb555[0x8000];

void __cdecl Raster_DrawPacked(unsigned char *dest, int stride, const unsigned char *data,
    int sourceWidth, int sourceX, int sourceY, int width, int height, const unsigned char *remap);
void __cdecl Raster_DrawPacked1(unsigned char *dest, int stride, const unsigned char *data,
    int sourceWidth, int sourceX, int sourceY, int width, int height, const unsigned char *remap);
void __cdecl Raster_DrawPacked2(unsigned char *dest, int stride, const unsigned char *data,
    int sourceWidth, int sourceX, int sourceY, int width, int height, const unsigned char *remap);
void __cdecl Raster_BlendPacked(unsigned char *dest, int stride, const unsigned char *data,
    int sourceWidth, int sourceX, int sourceY, int width, int height, const unsigned char *remap,
    const unsigned char *blend);
void __cdecl Raster_BlendPackedAlternate(unsigned char *dest, int stride, const unsigned char *data,
    int sourceWidth, int sourceX, int sourceY, int width, int height, const unsigned char *remap,
    const unsigned char *blend);
void __cdecl Raster_DrawPackedTinted(unsigned char *dest, int stride, const unsigned char *data,
    int sourceWidth, int sourceX, int sourceY, int width, int height, const unsigned char *remap,
    unsigned color, int originalY);
void __cdecl Raster_DrawPackedFormat1(unsigned char *dest, int stride, const unsigned char *data,
    int sourceWidth, int sourceX, int sourceY, int width, int height, const unsigned char *remap);
void __cdecl Raster_DrawPackedFormat2(unsigned char *dest, int stride, const unsigned char *data,
    int sourceWidth, int sourceX, int sourceY, int width, int height, const unsigned char *remap);
}

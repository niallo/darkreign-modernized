// LP64 override for src/graph_blit_shaded_bitmap.cpp (Graph_BlitShadedBitmap, RVA 0x9e370).
// Builds a contiguous 256-byte shade LUT from g_paletteShadeRow0 and g_paletteShadeRow1
// so Raster_BlitShaded never reads across separate global symbols (which are padded/reordered
// under ASan and macOS ld64).

#include "graph_draw.h"
#include "retail_strings.h"
#include <cstring>

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Raster_BlitShaded(const unsigned char *source, unsigned char *dest,
    int width, int height, int sourceSkip, int destSkip, const unsigned char *shadeTable);

extern unsigned char g_paletteShadeRow0[256];
extern unsigned char g_paletteShadeRow1[264];

extern const char retail_source_path_001f4904[];
extern const char retail_source_path_001f4934[];
extern const char retail_source_path_001f4960[];
extern const char retail_source_path_001f4994[];
extern const char retail_source_path_001f49c0[];
extern const char retail_source_path_001f49f4[];

extern const char g_graphShadedWidthCondition[];
extern const char g_graphShadedHeightCondition[];
extern const char g_graphShadedBitmapCondition[];
extern const char g_graphShadedBitmapDataCondition[];
extern const char g_graphShadedSourceCondition[];
extern const char g_graphShadedSourceDataCondition[];

void __fastcall Graph_BlitShadedBitmap(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int x, int y, const GraphBitmap *source, int x_size, int y_size,
    int intensity)
{
    int srcX = 0;
    int srcY = 0;

    if (x_size < 0)
        DR_ASSERT_AT(1126, retail_source_path_001f4904, g_graphShadedWidthCondition, "x_size >= 0");
    if (y_size < 0)
        DR_ASSERT_AT(1127, retail_source_path_001f4934, g_graphShadedHeightCondition, "y_size >= 0");
    if (!bitmap)
        DR_ASSERT_AT(1130, retail_source_path_001f4960, g_graphShadedBitmapCondition, "bitmap");
    if (!bitmap->pixels)
        DR_ASSERT_AT(1131, retail_source_path_001f4994, g_graphShadedBitmapDataCondition, "bitmap->data");
    if (!source)
        DR_ASSERT_AT(1132, retail_source_path_001f49c0, g_graphShadedSourceCondition, "source");
    if (!source->pixels)
        DR_ASSERT_AT(1133, retail_source_path_001f49f4, g_graphShadedSourceDataCondition, "source->data");

    int left, top, right, bottom;
    if (clip) {
        left = clip->x > 0 ? clip->x : 0;
        top = clip->y > 0 ? clip->y : 0;
        right = clip->x + clip->width < bitmap->width ? clip->x + clip->width : bitmap->width;
        bottom = clip->y + clip->height < bitmap->height ? clip->y + clip->height : bitmap->height;
    } else {
        left = 0;
        top = 0;
        right = bitmap->width;
        bottom = bitmap->height;
    }

    if (left > x) {
        srcX = left - x;
        x = left;
        x_size -= srcX;
        if (x_size <= 0)
            return;
    }
    if (x + x_size > right) {
        x_size = right - x;
        if (x_size <= 0)
            return;
    }
    if (y < top) {
        srcY = top - y;
        y = top;
        y_size -= srcY;
        if (y_size <= 0)
            return;
    }
    if (y + y_size > bottom) {
        y_size = bottom - y;
        if (y_size <= 0)
            return;
    }

    unsigned char *dest = bitmap->pixels + y * bitmap->width + x;
    int destSkip = bitmap->width - x_size;
    const unsigned char *src = source->pixels + srcY * source->width + srcX;
    int srcSkip = source->width - x_size;

    int shade = (intensity * 255) >> 16;
    if (shade <= 0)
        shade = 0;
    if (shade >= 255)
        shade = 255;

    // Retail indexed g_paletteShadeRow0 + (256 - shade), relying on g_paletteShadeRow1
    // immediately following g_paletteShadeRow0 in .bss. Assemble the contiguous 256-byte window safely.
    unsigned char shadeTable[256];
    int fromRow0 = shade;
    if (fromRow0 > 0) {
        std::memcpy(shadeTable, g_paletteShadeRow0 + (256 - shade), static_cast<size_t>(fromRow0));
    }
    if (fromRow0 < 256) {
        std::memcpy(shadeTable + fromRow0, g_paletteShadeRow1, static_cast<size_t>(256 - fromRow0));
    }
    Raster_BlitShaded(src, dest, x_size, y_size, srcSkip, destSkip, shadeTable);
}
}

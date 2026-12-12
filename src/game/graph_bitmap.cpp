#include "graph.h"

extern "C" {
GraphRgb g_graphPalette[256];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);

extern const char g_graphInitBitmapCondition[];
extern const char g_graphInitBitmapFile[];
extern const char g_graphFreeBitmapCondition[];
extern const char g_graphFreeBitmapFile[];
}

extern "C" unsigned __fastcall Graph_Initialize() {
    return 1;
}

extern "C" void __fastcall Graph_Shutdown() {
}

extern "C" void __fastcall Graph_GetPalette(GraphRgb *destination, int first, int count) {
    unsigned char *component = reinterpret_cast<unsigned char *>(destination);
    for (int index = first; index < first + count; ++index) {
        *component++ = g_graphPalette[index].red;
        *component++ = g_graphPalette[index].green;
        *component++ = g_graphPalette[index].blue;
    }
}

#include "win32_shims/windows.h"

extern "C" {
PALETTEENTRY g_graphVideoPalette[256];
HRESULT __fastcall Engine_WritePalette(const PALETTEENTRY *entries, int first, int count);
}

extern "C" void __fastcall Graph_SetPalette(const GraphRgb *palette, int first, int count) {
    const unsigned char *component = reinterpret_cast<const unsigned char *>(palette);
    for (int index = first; index < first + count; ++index) {
        g_graphPalette[index].red = *component;
        g_graphVideoPalette[index].peRed = *component++ << 2;
        g_graphPalette[index].green = *component;
        g_graphVideoPalette[index].peGreen = *component++ << 2;
        g_graphPalette[index].blue = *component;
        g_graphVideoPalette[index].peBlue = *component++ << 2;
        g_graphVideoPalette[index].peFlags = 0;
    }
    Engine_WritePalette(g_graphVideoPalette, first, count);
}

extern "C" void __fastcall Graph_ScalePalette(GraphRgb *destination, const GraphRgb *source, int first, int count,
                                             unsigned redScale, unsigned greenScale, unsigned blueScale) {
    unsigned char *out = reinterpret_cast<unsigned char *>(destination + first);
    const unsigned char *in = reinterpret_cast<const unsigned char *>(source + first);
    if (count > 0) {
        do {
            *out++ = (*in++ * redScale) >> 8;
            *out++ = (*in++ * greenScale) >> 8;
            *out++ = (*in++ * blueScale) >> 8;
        } while (--count);
    }
}

extern "C" unsigned __fastcall Graph_InitBitmap(GraphBitmap *bitmap, int width, int height, unsigned char *pixels) {
    if (!bitmap)
        Game_Assert(2499, g_graphInitBitmapFile, g_graphInitBitmapCondition);
    bitmap->width = width;
    bitmap->height = height;
    if (!pixels) {
        bitmap->pixels = static_cast<unsigned char *>(Game_Allocate(static_cast<unsigned>(width) * height));
        bitmap->externalPixels = 0;
    } else {
        bitmap->externalPixels = 1;
        bitmap->pixels = pixels;
    }
    return bitmap->pixels != 0;
}

extern "C" void __fastcall Graph_FreeBitmap(GraphBitmap *bitmap) {
    if (!bitmap)
        Game_Assert(2518, g_graphFreeBitmapFile, g_graphFreeBitmapCondition);
    if (bitmap->pixels && !bitmap->externalPixels) {
        Game_FreeSlot(&bitmap->pixels);
        bitmap->pixels = 0;
    }
}

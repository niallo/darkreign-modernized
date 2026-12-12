// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include "graph.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);

extern const char g_graphInitBitmapCondition[] = "bitmap";
extern const char g_graphInitBitmapFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphFreeBitmapCondition[] = "bitmap";
extern const char g_graphFreeBitmapFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
}

#include "file_io.h"
#include <string.h>

struct PcxHeader {
    unsigned char manufacturer;
    unsigned char version;
    unsigned char encoding;
    unsigned char bitsPerPixel;
    short left;
    short top;
    short right;
    short bottom;
    short horizontalDpi;
    short verticalDpi;
    unsigned char smallPalette[48];
    unsigned char reserved;
    unsigned char planes;
    short bytesPerLine;
    short paletteType;
    unsigned char filler[58];
};

extern "C" {
FILE *g_pcxStream;
unsigned g_pcxReadCount;
PcxHeader g_pcxHeader;
extern const char g_pcxReadMode[] = "rb";
extern const char g_pcxWriteMode[] = "wb";
extern const char g_pcxSaveBitmapCondition[] = "bitmap";
extern const char g_pcxSaveBitmapFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_pcxSaveDataCondition[] = "bitmap->data";
extern const char g_pcxSaveDataFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_pcxSavePaletteCondition[] = "palette";
extern const char g_pcxSavePaletteFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_pcxSaveFilenameCondition[] = "filename";
extern const char g_pcxSaveFilenameFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_pcxSavePathCondition[] = "*filename";
extern const char g_pcxSavePathFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
}

static inline unsigned openPcx(const char *path) {
    g_pcxStream = Game_FOpen(path, g_pcxReadMode);
    if (!g_pcxStream)
        return 0;
    fseek(g_pcxStream, 0, SEEK_SET);
    g_pcxReadCount = fread(&g_pcxHeader, sizeof(g_pcxHeader), 1, g_pcxStream);
    if (g_pcxReadCount == 1 && g_pcxHeader.manufacturer == 10)
        return 1;
    fclose(g_pcxStream);
    return 0;
}

extern "C" unsigned __fastcall Graph_ReadPcxSize(const char *path, int *width, int *height) {
    *width = 0;
    *height = 0;
    if (openPcx(path)) {
        *width = g_pcxHeader.right + 1;
        *height = g_pcxHeader.bottom + 1;
        fclose(g_pcxStream);
        return 1;
    }
    return 0;
}

extern "C" unsigned __fastcall Graph_ReadPcxPalette(const char *path, GraphRgb *palette) {
    if (!openPcx(path))
        return 0;
    fseek(g_pcxStream, -768, SEEK_END);
    unsigned char *component = reinterpret_cast<unsigned char *>(palette);
    for (int index = 0; index < 256; ++index) {
        GraphRgb color;
        g_pcxReadCount = fread(&color, sizeof(color), 1, g_pcxStream);
        if (g_pcxReadCount != 1) {
            fclose(g_pcxStream);
            return 0;
        }
        *component++ = color.red >> 2;
        *component++ = color.green >> 2;
        *component++ = color.blue >> 2;
    }
    fclose(g_pcxStream);
    return 1;
}

extern "C" FILE *__fastcall Graph_OpenPcxWriter(const char *path, const GraphBitmap *bitmap) {
    g_pcxHeader.manufacturer = 10;
    g_pcxHeader.version = 5;
    g_pcxHeader.encoding = 1;
    g_pcxHeader.bitsPerPixel = 8;
    g_pcxHeader.left = 0;
    g_pcxHeader.top = 0;
    g_pcxHeader.right = bitmap->width - 1;
    g_pcxHeader.bottom = bitmap->height - 1;
    g_pcxHeader.reserved = 0;
    g_pcxHeader.planes = 1;
    g_pcxHeader.horizontalDpi = 0;
    g_pcxHeader.verticalDpi = 0;
    g_pcxHeader.bytesPerLine = bitmap->width;
    g_pcxHeader.paletteType = 1;
    memset(g_pcxHeader.smallPalette, 0, sizeof(g_pcxHeader.smallPalette));
    memset(g_pcxHeader.filler, 0, sizeof(g_pcxHeader.filler));
    FILE *stream = fopen(path, g_pcxWriteMode);
    if (stream)
        fwrite(&g_pcxHeader, sizeof(g_pcxHeader), 1, stream);
    return stream;
}

static inline unsigned writePalette(FILE *stream, const GraphRgb *palette) {
    unsigned char marker = 12;
    fwrite(&marker, 1, 1, stream);
    int index;
    const unsigned char *components = reinterpret_cast<const unsigned char *>(palette);
    for (index = 0; index < 256; ++index) {
        GraphRgb color;
        color.red = *components++ << 2;
        color.green = *components++ << 2;
        color.blue = *components++ << 2;
        if (fwrite(&color, sizeof(color), 1, stream) != 1) {
            fclose(stream);
            return 0;
        }
    }
    fclose(stream);
    return 1;
}

extern "C" unsigned __fastcall Graph_WritePcxPalette(FILE *stream, const GraphRgb *palette) {
    return writePalette(stream, palette);
}

static inline unsigned writePixels(FILE *stream, const GraphBitmap *bitmap) {
    const unsigned char *pixels = bitmap->pixels;
    for (int row = 0; row < bitmap->height; ++row) {
        for (int column = 0; column < bitmap->width; ++column) {
            unsigned char value = *pixels++;
            if (value >= 0xc0) {
                unsigned char escape = 0xc1;
                fwrite(&escape, 1, 1, stream);
            }
            fwrite(&value, 1, 1, stream);
        }
    }
    return 1;
}

extern "C" unsigned __fastcall Graph_WritePcxPixels(FILE *stream, const GraphBitmap *bitmap) {
    return writePixels(stream, bitmap);
}

extern "C" unsigned __fastcall Graph_SavePcx(const char *path, const GraphBitmap *bitmap, const GraphRgb *palette) {
    if (!bitmap)
        Game_Assert(2958, g_pcxSaveBitmapFile, g_pcxSaveBitmapCondition);
    if (!bitmap->pixels)
        Game_Assert(2959, g_pcxSaveDataFile, g_pcxSaveDataCondition);
    if (!palette)
        Game_Assert(2962, g_pcxSavePaletteFile, g_pcxSavePaletteCondition);
    if (!path)
        Game_Assert(2963, g_pcxSaveFilenameFile, g_pcxSaveFilenameCondition);
    if (!*path)
        Game_Assert(2964, g_pcxSavePathFile, g_pcxSavePathCondition);
    FILE *stream = Graph_OpenPcxWriter(path, bitmap);
    if (stream) {
        writePixels(stream, bitmap);
        if (writePalette(stream, palette))
            return 1;
    }
    return 0;
}
struct GraphDirtyGrid {
    unsigned char *data;
    int externalData;
    int columns;
    int rows;
};

extern "C" {
extern const char g_graphGridWidthCondition[] = "x_size % GRAPH_DIRTY_GRID_X_CELL_SIZE == 0";
extern const char g_graphGridWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphGridHeightCondition[] = "y_size % GRAPH_DIRTY_GRID_Y_CELL_SIZE == 0";
extern const char g_graphGridHeightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_graphGridFreeCondition[] = "grid";
extern const char g_graphGridFreeFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
}

extern "C" unsigned __fastcall Graph_InitDirtyGrid(GraphDirtyGrid *grid, int width, int height, unsigned char *data) {
    if (width % 16 != 0)
        Game_Assert(2539, g_graphGridWidthFile, g_graphGridWidthCondition);
    if (height % 16 != 0)
        Game_Assert(2540, g_graphGridHeightFile, g_graphGridHeightCondition);
    grid->columns = width / 16;
    grid->rows = height / 16;
    if (!data) {
        data = static_cast<unsigned char *>(Game_Allocate(static_cast<unsigned>(grid->columns) * grid->rows));
        grid->externalData = 0;
        grid->data = data;
    } else {
        grid->externalData = 1;
        grid->data = data;
    }
    if (grid->data) {
        for (int index = 0; index < grid->columns * grid->rows; ++index)
            grid->data[index] = 2;
    }
    return grid->data != 0;
}

extern "C" void __fastcall Graph_FreeDirtyGrid(GraphDirtyGrid *grid) {
    if (!grid)
        Game_Assert(2564, g_graphGridFreeFile, g_graphGridFreeCondition);
    if (grid->data && !grid->externalData) {
        Game_FreeSlot(&grid->data);
        grid->data = 0;
    }
}

#include "video.h"

extern "C" void __fastcall Graph_ClearScreens() {
    Video_ClearPrimarySurface();
    Video_ClearDrawingSurface();
    Video_ClearBackSurface();
}

extern "C" void __cdecl Raster_Fill(unsigned char *pixels, int rowSkip, int width, int height, int color);
extern "C" const char g_graphDirtyRectGridCondition[] = "grid";
extern "C" const char g_graphDirtyRectGridFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphDirtyRectDataCondition[] = "grid->data";
extern "C" const char g_graphDirtyRectDataFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphDirtyRectXCondition[] = "x >= 0";
extern "C" const char g_graphDirtyRectXFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphDirtyRectYCondition[] = "y >= 0";
extern "C" const char g_graphDirtyRectYFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphDirtyRectRightCondition[] = "((x + x_size - 1) / GRAPH_DIRTY_GRID_X_CELL_SIZE) < grid->x_grid_size";
extern "C" const char g_graphDirtyRectRightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern "C" const char g_graphDirtyRectBottomCondition[] = "((y + y_size - 1) / GRAPH_DIRTY_GRID_Y_CELL_SIZE) < grid->y_grid_size";
extern "C" const char g_graphDirtyRectBottomFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";

extern "C" void __fastcall Graph_MarkDirtyRect(GraphDirtyGrid *grid, int x, int y, int width, int height, int state) {
    if (!grid)
        Game_Assert(2579, g_graphDirtyRectGridFile, g_graphDirtyRectGridCondition);
    if (!grid->data)
        Game_Assert(2580, g_graphDirtyRectDataFile, g_graphDirtyRectDataCondition);
    if (x < 0)
        Game_Assert(2581, g_graphDirtyRectXFile, g_graphDirtyRectXCondition);
    if (y < 0)
        Game_Assert(2582, g_graphDirtyRectYFile, g_graphDirtyRectYCondition);

    int right = (x + width - 1) / 16;
    if (right >= grid->columns)
        Game_Assert(2583, g_graphDirtyRectRightFile, g_graphDirtyRectRightCondition);
    int bottom = (y + height - 1) / 16;
    if (bottom >= grid->rows)
        Game_Assert(2584, g_graphDirtyRectBottomFile, g_graphDirtyRectBottomCondition);

    int stride = grid->columns;
    struct DirtyRow { int index; } row;
    int left;
    row.index = y / 16;
    left = x / 16;
    unsigned char *pixels = grid->data + row.index * stride + left;
    int columns = 1 + right - left;
    int rows = 1 + bottom - row.index;
    int rowSkip = stride - columns;
    Raster_Fill(pixels, rowSkip, columns, rows, state);
}

extern "C" {
extern const char g_pcxLoadBitmapCondition[] = "bitmap";
extern const char g_pcxLoadBitmapFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_pcxLoadDataCondition[] = "bitmap->data";
extern const char g_pcxLoadDataFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_pcxLoadWidthCondition[] = "bitmap->x_size >= pcx_header.width";
extern const char g_pcxLoadWidthFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
extern const char g_pcxLoadHeightCondition[] = "bitmap->y_size >= pcx_header.height";
extern const char g_pcxLoadHeightFile[] = "D:\\Dev\\Projects\\DarkReign\\Graph.c";
}

extern "C" unsigned __fastcall Graph_ReadPcxPixels(const char *path, GraphBitmap *bitmap) {
    if (!bitmap)
        Game_Assert(2755, g_pcxLoadBitmapFile, g_pcxLoadBitmapCondition);
    if (!bitmap->pixels)
        Game_Assert(2756, g_pcxLoadDataFile, g_pcxLoadDataCondition);
    if (!openPcx(path))
        return 0;
    if (bitmap->width < g_pcxHeader.right)
        Game_Assert(2763, g_pcxLoadWidthFile, g_pcxLoadWidthCondition);
    if (bitmap->height < g_pcxHeader.bottom)
        Game_Assert(2764, g_pcxLoadHeightFile, g_pcxLoadHeightCondition);

    fseek(g_pcxStream, 0, SEEK_END);
    long size = ftell(g_pcxStream);
    unsigned char *data = static_cast<unsigned char *>(Game_Allocate(size));
    if (!data)
        return 0;
    fseek(g_pcxStream, 0, SEEK_SET);
    fread(data, 1, size, g_pcxStream);
    int height = g_pcxHeader.bottom + 1;
    unsigned char *decoded = bitmap->pixels;
    int width = g_pcxHeader.right + 1;
    const unsigned char *encoded = data + sizeof(PcxHeader);
    unsigned char code;
    int pixelCount = width * height;
    for (int index = 0; index < pixelCount; ) {
        code = *encoded++;
        if (code >= 0xc0) {
            unsigned char value = *encoded;
            code -= 0xc0;
            ++encoded;
            index += code;
            while (code--)
                *decoded++ = value;
        } else {
            *decoded++ = code;
            ++index;
        }
    }
    Game_FreeSlot(&data);
    fclose(g_pcxStream);
    return 1;
}

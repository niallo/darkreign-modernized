#include "graph_draw.h"
#include "retail_strings.h"

// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE decoded RVA 0x9f2e0..0x9f61b
// (size 827 bytes, queue symbol @provisional_sub_9f2e0@48, D:\Dev\Projects\DarkReign\Graph.c).
// Blits a source bitmap rectangle scaled (nearest-neighbor fixed-point stepping)
// into a destination bitmap rectangle without clipping.

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char g_graphBlitScaledBitmapFile[];          // RVA 0x1f4f04
extern const char g_graphBlitScaledBitmapDataFile[];      // RVA 0x1f4f38
extern const char g_graphBlitScaledDestXFile[];           // RVA 0x1f4f68
extern const char g_graphBlitScaledDestYFile[];           // RVA 0x1f4f98
extern const char g_graphBlitScaledDestWidthFile[];       // RVA 0x1f4fcc
extern const char g_graphBlitScaledDestHeightFile[];      // RVA 0x1f5000
extern const char g_graphBlitScaledDestRightFile[];       // RVA 0x1f504c
extern const char g_graphBlitScaledDestBottomFile[];      // RVA 0x1f5098
extern const char g_graphBlitScaledSourceFile[];          // RVA 0x1f50c4
extern const char g_graphBlitScaledSourceDataFile[];      // RVA 0x1f50f8
extern const char g_graphBlitScaledSrcXFile[];            // RVA 0x1f5128
extern const char g_graphBlitScaledSrcYFile[];            // RVA 0x1f5158
extern const char g_graphBlitScaledSrcWidthFile[];        // RVA 0x1f518c
extern const char g_graphBlitScaledSrcHeightFile[];       // RVA 0x1f51c0
extern const char g_graphBlitScaledSrcRightFile[];        // RVA 0x1f520c
extern const char g_graphBlitScaledSrcBottomFile[];       // RVA 0x1f5258
extern const char g_graphBlitScaledClipNullFile[];        // RVA 0x1f528c

extern const char g_graphBlitScaledBitmapCondition[];     // RVA 0x1f4efc
extern const char g_graphBlitScaledBitmapDataCondition[]; // RVA 0x1f4f28
extern const char g_graphBlitScaledDestXCondition[];      // RVA 0x1f4f5c
extern const char g_graphBlitScaledDestYCondition[];      // RVA 0x1f4f8c
extern const char g_graphBlitScaledDestWidthCondition[];  // RVA 0x1f4fbc
extern const char g_graphBlitScaledDestHeightCondition[]; // RVA 0x1f4ff0
extern const char g_graphBlitScaledDestRightCondition[];  // RVA 0x1f5024
extern const char g_graphBlitScaledDestBottomCondition[]; // RVA 0x1f5070
extern const char g_graphBlitScaledSourceCondition[];     // RVA 0x1f50bc
extern const char g_graphBlitScaledSourceDataCondition[]; // RVA 0x1f50e8
extern const char g_graphBlitScaledSrcXCondition[];       // RVA 0x1f511c
extern const char g_graphBlitScaledSrcYCondition[];       // RVA 0x1f514c
extern const char g_graphBlitScaledSrcWidthCondition[];   // RVA 0x1f517c
extern const char g_graphBlitScaledSrcHeightCondition[];  // RVA 0x1f51b0
extern const char g_graphBlitScaledSrcRightCondition[];   // RVA 0x1f51e4
extern const char g_graphBlitScaledSrcBottomCondition[];  // RVA 0x1f5230
extern const char g_graphBlitScaledClipNullCondition[];   // RVA 0x1f527c
}

static inline void ComputeFixedStep(unsigned int *stepInt, unsigned int *stepFrac, int num, int den)
{
    unsigned int uDen = (unsigned int)den;
    unsigned int hi = (unsigned int)(num >> 16);
    unsigned int lo = ((unsigned int)num) << 16;
    unsigned int quotient;

    if (uDen == 0 || hi >= uDen) {
        volatile unsigned int zero = 0;
        *stepInt = lo / zero;
        *stepFrac = 0;
        return;
    }

    if (hi == 0) {
        quotient = lo / uDen;
    } else {
        unsigned int rem = hi;
        int bit;
        quotient = 0;
        for (bit = 0; bit < 32; ++bit) {
            int carry = (rem & 0x80000000u) != 0;
            rem = (rem << 1) | ((lo >> 31) & 1u);
            lo <<= 1;
            quotient <<= 1;
            if (carry || rem >= uDen) {
                rem -= uDen;
                quotient |= 1u;
            }
        }
    }

    *stepInt = quotient >> 16;
    *stepFrac = quotient << 16;
}

extern "C" void __fastcall Graph_BlitScaled(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid,
    int dest_x,
    int dest_y,
    int dest_x_size,
    int dest_y_size,
    const GraphBitmap *source,
    int src_x,
    int src_y,
    int src_x_size,
    int src_y_size)
{
    unsigned int xStepInt;
    unsigned int xStepFrac;
    unsigned int yStepInt;
    unsigned int yStepFrac;
    unsigned int srcRowOffset;
    unsigned int yFrac;
    unsigned char *dstPtr;
    const unsigned char *srcOrigin;
    const unsigned char *srcPtr;

    (void)dirtyGrid;

    ComputeFixedStep(&xStepInt, &xStepFrac, src_x_size, dest_x_size);
    ComputeFixedStep(&yStepInt, &yStepFrac, src_y_size, dest_y_size);

    if (!bitmap)
        DR_ASSERT_FILE_AT(1799, g_graphBlitScaledBitmapFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledBitmapCondition, "bitmap");
    if (!bitmap->pixels)
        DR_ASSERT_FILE_AT(1800, g_graphBlitScaledBitmapDataFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledBitmapDataCondition, "bitmap->data");
    if (dest_x < 0)
        DR_ASSERT_FILE_AT(1801, g_graphBlitScaledDestXFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledDestXCondition, "dest_x >= 0");
    if (dest_y < 0)
        DR_ASSERT_FILE_AT(1802, g_graphBlitScaledDestYFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledDestYCondition, "dest_y >= 0");
    if (dest_x_size <= 0)
        DR_ASSERT_FILE_AT(1803, g_graphBlitScaledDestWidthFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledDestWidthCondition, "dest_x_size > 0");
    if (dest_y_size <= 0)
        DR_ASSERT_FILE_AT(1804, g_graphBlitScaledDestHeightFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledDestHeightCondition, "dest_y_size > 0");
    if (dest_x + dest_x_size > bitmap->width)
        DR_ASSERT_FILE_AT(1805, g_graphBlitScaledDestRightFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledDestRightCondition, "dest_x + dest_x_size <= bitmap->x_size");
    if (dest_y + dest_y_size > bitmap->height)
        DR_ASSERT_FILE_AT(1806, g_graphBlitScaledDestBottomFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledDestBottomCondition, "dest_y + dest_y_size <= bitmap->y_size");

    if (!source)
        DR_ASSERT_FILE_AT(1808, g_graphBlitScaledSourceFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledSourceCondition, "source");
    if (!source->pixels)
        DR_ASSERT_FILE_AT(1809, g_graphBlitScaledSourceDataFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledSourceDataCondition, "source->data");
    if (src_x < 0)
        DR_ASSERT_FILE_AT(1810, g_graphBlitScaledSrcXFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledSrcXCondition, "src_x >= 0");
    if (src_y < 0)
        DR_ASSERT_FILE_AT(1811, g_graphBlitScaledSrcYFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledSrcYCondition, "src_y >= 0");
    if (src_x_size <= 0)
        DR_ASSERT_FILE_AT(1812, g_graphBlitScaledSrcWidthFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledSrcWidthCondition, "src_x_size > 0");
    if (src_y_size <= 0)
        DR_ASSERT_FILE_AT(1813, g_graphBlitScaledSrcHeightFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledSrcHeightCondition, "src_y_size > 0");
    if (src_x + src_x_size > source->width)
        DR_ASSERT_FILE_AT(1814, g_graphBlitScaledSrcRightFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledSrcRightCondition, "src_x + src_x_size <= source->x_size");
    if (src_y + src_y_size > source->height)
        DR_ASSERT_FILE_AT(1815, g_graphBlitScaledSrcBottomFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledSrcBottomCondition, "src_y + src_y_size <= source->y_size");
    if (clip != 0)
        DR_ASSERT_FILE_AT(1816, g_graphBlitScaledClipNullFile, "D:\\Dev\\Projects\\DarkReign\\Graph.c",
            g_graphBlitScaledClipNullCondition, "clip == NULL");

    srcRowOffset = 0;
    yFrac = 0;
    dstPtr = bitmap->pixels + dest_y * bitmap->width + dest_x;
    srcOrigin = source->pixels + src_y * source->width + src_x;
    srcPtr = srcOrigin;

    do {
        unsigned int xFrac = 0;
        int xCount = dest_x_size;
        do {
            unsigned int prevXFrac;
            *dstPtr++ = *srcPtr;
            prevXFrac = xFrac;
            xFrac += xStepFrac;
            srcPtr += xStepInt + (xFrac < prevXFrac ? 1u : 0u);
        } while (--xCount != 0);

        dstPtr -= dest_x_size;
        srcPtr = srcOrigin + srcRowOffset * source->width;
        dstPtr += bitmap->width;
        {
            unsigned int prevYFrac = yFrac;
            yFrac += yStepFrac;
            srcRowOffset += yStepInt + (yFrac < prevYFrac ? 1u : 0u);
        }
    } while (--dest_y_size != 0);
}

// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x9db30, 0x9e0a8) (1400 bytes).
// Queue symbol: @provisional_draw_circle_9db30@28
// Source file: D:\Dev\Projects\DarkReign\Graph.c (asserts at lines 692-694)
// Semantic name: Graph_DrawCircle (@Graph_DrawCircle@28)

#include "graph_draw.h"
#include "retail_strings.h"

extern "C" {
extern const char retail_source_path_001f47b4[];
extern const char retail_source_path_001f47e8[];
extern const char retail_source_path_001f4814[];
extern const char g_graphDrawCircleBitmapCondition[];
extern const char g_graphDrawCircleDataCondition[];
extern const char g_graphDrawCircleClipCondition[];
extern unsigned char g_graphCircleStepTable[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Graph_DrawCircleOutline(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *grid, int centerX, int centerY, int radius, int color);

void __cdecl Raster_DrawCircleOctantBottomRightX(
    unsigned char *rowPtr, int rowPitch, const unsigned char *stepTable,
    int startX, int minY, int maxX, int startY,
    int clipLeft, int clipTop, int clipRight, int clipBottom, int color);
void __cdecl Raster_DrawCircleOctantTopRightX(
    unsigned char *rowPtr, int rowPitch, const unsigned char *stepTable,
    int startX, int startY, int maxX, int maxY,
    int clipLeft, int clipTop, int clipRight, int clipBottom, int color);
void __cdecl Raster_DrawClippedStepLineX(
    unsigned char *rowPtr, int rowPitch, const unsigned char *stepTable,
    int minX, int minY, int startX, int startY,
    int clipLeft, int clipTop, int clipRight, int clipBottom, int color);
void __cdecl Raster_DrawCircleOctantTopLeftX(
    unsigned char *rowPtr, int rowPitch, const unsigned char *stepTable,
    int minX, int startY, int startX, int maxY,
    int clipLeft, int clipTop, int clipRight, int clipBottom, int color);
void __cdecl Raster_DrawCircleOctantBottomRightY(
    unsigned char *rowPtr, int rowPitch, const unsigned char *stepTable,
    int minX, int startY, int startX, int maxY,
    int clipLeft, int clipTop, int clipRight, int clipBottom, int color);
void __cdecl Raster_DrawClippedStepLineY(
    unsigned char *rowPtr, int rowPitch, const unsigned char *stepTable,
    int minX, int minY, int startX, int startY,
    int clipLeft, int clipTop, int clipRight, int clipBottom, int color);
void __cdecl Raster_DrawCircleOctantBottomLeftY(
    unsigned char *rowPtr, int rowPitch, const unsigned char *stepTable,
    int startX, int startY, int maxX, int maxY,
    int clipLeft, int clipTop, int clipRight, int clipBottom, int color);
void __cdecl Raster_DrawCircleOctantTopLeftY(
    unsigned char *rowPtr, int rowPitch, const unsigned char *stepTable,
    int startX, int minY, int maxX, int startY,
    int clipLeft, int clipTop, int clipRight, int clipBottom, int color);
}

extern "C" void __fastcall Graph_DrawCircle(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *grid,
    int centerX,
    int centerY,
    int radius,
    int color)
{
    if (!bitmap)
        DR_ASSERT_AT(692, retail_source_path_001f47b4, g_graphDrawCircleBitmapCondition, "bitmap");
    if (!bitmap->pixels)
        DR_ASSERT_AT(693, retail_source_path_001f47e8, g_graphDrawCircleDataCondition, "bitmap->data");
    if (!clip)
        DR_ASSERT_AT(694, retail_source_path_001f4814, g_graphDrawCircleClipCondition, "clip");

    if (radius >= 512) {
        Graph_DrawCircleOutline(bitmap, clip, grid, centerX, centerY, radius, color);
        return;
    }

    int clipLeft = clip->x > 0 ? clip->x : 0;
    int clipRight = clip->x + clip->width < bitmap->width ? clip->x + clip->width : bitmap->width;
    int clipTop = clip->y > 0 ? clip->y : 0;
    int clipBottom = clip->y + clip->height < bitmap->height ? clip->y + clip->height : bitmap->height;

    int minCircleX = centerX - radius;
    if (clipRight <= minCircleX)
        return;
    int maxCircleX = centerX + radius;
    if (clipLeft > maxCircleX)
        return;
    int minCircleY = centerY - radius;
    if (clipBottom <= minCircleY)
        return;
    int maxCircleY = centerY + radius;
    if (clipTop > maxCircleY)
        return;

    int pitch = bitmap->width;
    if (radius == 0) {
        bitmap->pixels[centerY * pitch + centerX] = (unsigned char)color;
        return;
    }

    int x = 0;
    int y = radius;
    int error = 3 - 2 * radius;
    int stepCount = 0;

    while (x <= y) {
        if (error < 0) {
            g_graphCircleStepTable[stepCount] = 0;
            error += 4 * x + 6;
        } else {
            g_graphCircleStepTable[stepCount] = 1;
            error += 4 * (x - y) + 10;
            --y;
        }
        ++stepCount;
        ++x;
    }
    g_graphCircleStepTable[stepCount] = 0;

    int adjust = 1 - ((y - stepCount) & 1);
    int octRight = centerX + stepCount - 1;
    int octLeft = centerX - stepCount + 1;
    int octBottom = centerY + stepCount - 1;
    int octTop = centerY - stepCount + 1;

    if (clipLeft <= octRight && clipRight > centerX && clipTop <= maxCircleY && clipBottom > octBottom) {
        int endX = (clipRight - 1 < octRight) ? (clipRight - 1) : octRight;
        int endY = (clipTop > octBottom) ? clipTop : octBottom;
        Raster_DrawCircleOctantBottomRightX(
            bitmap->pixels + maxCircleY * pitch, pitch, g_graphCircleStepTable,
            centerX, endY, endX, maxCircleY,
            clipLeft, clipTop, clipRight, clipBottom, color);
    }

    if (clipLeft <= octRight && clipRight > centerX && clipTop <= octTop && clipBottom > minCircleY) {
        int endX = (clipRight - 1 < octRight) ? (clipRight - 1) : octRight;
        int endY = (clipBottom - 1 < octTop) ? (clipBottom - 1) : octTop;
        Raster_DrawCircleOctantTopRightX(
            bitmap->pixels + minCircleY * pitch, pitch, g_graphCircleStepTable,
            centerX, minCircleY, endX, endY,
            clipLeft, clipTop, clipRight, clipBottom, color);
    }

    if (clipLeft <= centerX && clipRight > octLeft && clipTop <= maxCircleY && clipBottom > octBottom) {
        int startX = (clipLeft > octLeft) ? clipLeft : octLeft;
        int startY = (clipTop > octBottom) ? clipTop : octBottom;
        Raster_DrawClippedStepLineX(
            bitmap->pixels + maxCircleY * pitch, pitch, g_graphCircleStepTable,
            startX, startY, centerX, maxCircleY,
            clipLeft, clipTop, clipRight, clipBottom, color);
    }

    if (clipLeft <= centerX && clipRight > octLeft && clipTop <= octTop && clipBottom > minCircleY) {
        int startX = (clipLeft > octLeft) ? clipLeft : octLeft;
        int endY = (clipBottom - 1 < octTop) ? (clipBottom - 1) : octTop;
        Raster_DrawCircleOctantTopLeftX(
            bitmap->pixels + minCircleY * pitch, pitch, g_graphCircleStepTable,
            startX, minCircleY, centerX, endY,
            clipLeft, clipTop, clipRight, clipBottom, color);
    }

    octBottom -= adjust;
    if (clipLeft <= maxCircleX && clipRight > octRight && clipTop <= octBottom && clipBottom > centerY) {
        int startX = (clipLeft > octRight) ? clipLeft : octRight;
        int endY = (clipBottom - 1 < octBottom) ? (clipBottom - 1) : octBottom;
        Raster_DrawCircleOctantBottomRightY(
            bitmap->pixels + centerY * pitch, pitch, g_graphCircleStepTable,
            startX, centerY, maxCircleX, endY,
            clipLeft, clipTop, clipRight, clipBottom, color);
    }

    octTop += adjust;
    if (clipLeft <= maxCircleX && clipRight > octRight && clipTop <= centerY && clipBottom > octTop) {
        int startX = (clipLeft > octRight) ? clipLeft : octRight;
        int startY = (clipTop > octTop) ? clipTop : octTop;
        Raster_DrawClippedStepLineY(
            bitmap->pixels + centerY * pitch, pitch, g_graphCircleStepTable,
            startX, startY, maxCircleX, centerY,
            clipLeft, clipTop, clipRight, clipBottom, color);
    }

    if (clipLeft <= octLeft && clipRight > minCircleX && clipTop <= octBottom && clipBottom > centerY) {
        int endX = (clipRight - 1 < octLeft) ? (clipRight - 1) : octLeft;
        int endY = (clipBottom - 1 < octBottom) ? (clipBottom - 1) : octBottom;
        Raster_DrawCircleOctantBottomLeftY(
            bitmap->pixels + centerY * pitch, pitch, g_graphCircleStepTable,
            minCircleX, centerY, endX, endY,
            clipLeft, clipTop, clipRight, clipBottom, color);
    }

    if (clipLeft <= octLeft && clipRight > minCircleX && clipTop <= centerY && clipBottom > octTop) {
        int endX = (clipRight - 1 < octLeft) ? (clipRight - 1) : octLeft;
        int startY = (clipTop > octTop) ? clipTop : octTop;
        Raster_DrawCircleOctantTopLeftY(
            bitmap->pixels + centerY * pitch, pitch, g_graphCircleStepTable,
            minCircleX, startY, endX, centerY,
            clipLeft, clipTop, clipRight, clipBottom, color);
    }
}

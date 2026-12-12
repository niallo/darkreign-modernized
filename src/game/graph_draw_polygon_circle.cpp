// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0x9e0b0, 0x9e19a) (234 bytes).
// Queue symbol: provisional_sub_9e0b0
// Source file: D:\Dev\Projects\DarkReign\Graph.c (asserts at lines 990-991)
// Semantic name: Graph_DrawPolygonCircle (@Graph_DrawPolygonCircle@28)

#include <math.h>

#include "graph_draw.h"
#include "retail_strings.h"

extern "C" {
extern const char retail_source_path_001f4840[];
extern const char retail_source_path_001f4874[];
extern const char g_graphDrawPolygonCircleBitmapCondition[];
extern const char g_graphDrawPolygonCircleDataCondition[];

extern const double g_graphCircleHalfStepNeg; // RVA 0x1b23c0: -0.04908738521875 (-pi/64)
extern const double g_graphCircleAngleStep;   // RVA 0x1b23d0:  0.0981747704375  (2*pi/64)
extern const double g_graphAngleTwoPiDouble;  // RVA 0x1b23d8:  6.283185308      (2*pi)

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Graph_DrawLine(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *grid,
    int x0,
    int y0,
    int x1,
    int y1,
    int color);

void __fastcall Graph_DrawPolygonCircle(
    GraphBitmap *bitmap,
    const GraphClipRect *clip,
    GraphDirtyGrid *grid,
    int centerX,
    int centerY,
    int radius,
    int color)
{
    if (!bitmap)
        DR_ASSERT_AT(990, retail_source_path_001f4840, g_graphDrawPolygonCircleBitmapCondition, "bitmap");
    if (!bitmap->pixels)
        DR_ASSERT_AT(991, retail_source_path_001f4874, g_graphDrawPolygonCircleDataCondition, "bitmap->data");

    double radiusD = (double)radius;
    int prevX = centerX + (int)(cos(g_graphCircleHalfStepNeg) * radiusD);
    int prevY = centerY + (int)(sin(g_graphCircleHalfStepNeg) * radiusD);

    double angle = 0.04908738521875;
    do {
        int nextX = centerX + (int)(cos(angle) * radiusD);
        int nextY = centerY + (int)(sin(angle) * radiusD);
        Graph_DrawLine(bitmap, clip, grid, prevX, prevY, nextX, nextY, color);
        prevX = nextX;
        prevY = nextY;
        angle += g_graphCircleAngleStep;
    } while (angle < g_graphAngleTwoPiDouble);
}
}

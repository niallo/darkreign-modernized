#pragma once

#include <array>

struct CurvePoint {
    signed char x, y, heading;
};
static_assert(sizeof(CurvePoint) == 3);
using MovementCurves = std::array<CurvePoint, 600>;

struct FogShadowSpan {
    int start, count;
};
using SpanGrid = std::array<std::array<FogShadowSpan, 20>, 20>;

extern "C" {
extern const std::array<float, 1024> g_directionCosTable;
extern MovementCurves g_moveCurves;
extern const SpanGrid g_fogShadowIndexTableA, g_fogShadowIndexTableB;
extern const std::array<unsigned short, 2268> g_fogShadowCellIndicesA;
extern const std::array<unsigned short, 2002> g_fogShadowCellIndicesB;
}

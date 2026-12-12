#include "game_tables.h"
#include <cmath>

// Direction angles are quantized to 1024 steps per turn. The original values were
// rounded to float before printing to six decimal places.
extern "C" {
extern const std::array<float, 1024> g_directionCosTable = [] {
    std::array<float, 1024> result{};
    constexpr double turn = 6.28318530717958647692;
    for (int i = 0; i < 1024; ++i) {
        float cosine = static_cast<float>(std::cos(turn * i / 1024));
        result[i] = static_cast<float>(std::round(cosine * 1e6) / 1e6);
    }
    result[256] = result[768] = 0;
    return result;
}();
}

namespace {

// A curve covers a 24-pixel tile in 100 steps. Only the lateral
// displacement and heading profiles differ between types of turn.
constexpr signed char turnY[100] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -2, -2, -2,
    -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3,
    -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3, -3,
    -3, -2, -2, -2, -2, -2, -2, -2, -2, -2, -1, -1, -1, -1, -1, -1, 0, 0, 0, 0
};
constexpr signed char turnHeading[100] = {
    0, 1, 1, 2, 3, 4, 4, 5, 6, 6, 7, 7, 8, 8, 9, 9, 9, 10, 10, 10,
    11, 11, 11, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 12, 12, 12,
    12, 12, 12, 11, 11, 11, 11, 10, 10, 10, 9, 9, 8, 8, 8, 7, 6, 6, 5, 5,
    4, 3, 3, 2, 1, 0, 0, 0, -1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12,
    -13, -14, -15, -16, -17, -18, -19, -20, -21, -22, -23, -24, -25, -26, -27, -28, -29, -29, -30, -31
};
constexpr signed char diagonalY[100] = {
    0, 0, 0, 0, 0, -1, -1, -1, -2, -2, -2, -2, -3, -3, -3, -4, -4, -4, -4, -5,
    -5, -5, -6, -6, -6, -7, -7, -7, -8, -8, -8, -9, -9, -9, -9, -10, -10, -10, -11, -11,
    -11, -12, -12, -12, -13, -13, -13, -14, -14, -14, -15, -15, -15, -15, -16, -16, -16, -17, -17, -17,
    -17, -18, -18, -18, -18, -19, -19, -19, -19, -20, -20, -20, -20, -20, -21, -21, -21, -21, -21, -22,
    -22, -22, -22, -22, -22, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23, -23
};
constexpr signed char diagonalHeading[100] = {
    32, 32, 32, 33, 33, 33, 34, 34, 34, 35, 35, 35, 35, 35, 36, 36, 36, 36, 36, 36,
    37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37, 37,
    37, 37, 37, 37, 37, 37, 37, 36, 36, 36, 36, 36, 36, 35, 35, 35, 35, 34, 34, 34,
    34, 33, 33, 33, 32, 32, 32, 31, 31, 30, 30, 29, 29, 28, 28, 27, 26, 26, 25, 24,
    23, 23, 22, 21, 20, 19, 18, 17, 16, 15, 13, 12, 11, 9, 8, 7, 5, 3, 2, 0
};
constexpr signed char reflectedHeading[100] = {
    31, 31, 31, 30, 30, 30, 29, 29, 29, 28, 28, 28, 28, 28, 27, 27, 27, 27, 27, 27,
    26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26,
    26, 26, 26, 26, 26, 26, 27, 27, 27, 27, 27, 27, 27, 28, 28, 28, 28, 29, 29, 29,
    29, 30, 30, 30, 31, 31, 31, 32, 32, 33, 33, 34, 34, 35, 35, 36, 37, 37, 38, 39,
    40, 40, 41, 42, 43, 44, 45, 46, 47, 48, 50, 51, 52, 54, 55, 57, 58, 60, 61, 63
};

constexpr MovementCurves movementCurves() {
    MovementCurves curves{};
    for (int i = 0; i < 100; ++i) {
        auto x = static_cast<signed char>(24 * i / 100);
        curves[i] = {x, 0, 0};
        curves[100 + i] = {x, turnY[i], turnHeading[i]};
        curves[200 + i] = {x, static_cast<signed char>(-turnY[i]), static_cast<signed char>(-turnHeading[i])};
        curves[300 + i] = {x, static_cast<signed char>(-x), 32};
        curves[400 + i] = {x, diagonalY[i], diagonalHeading[i]};
        curves[500 + i] = {static_cast<signed char>(-diagonalY[i]), static_cast<signed char>(-x), reflectedHeading[i]};
    }
    return curves;
}
} // namespace

extern "C" {
MovementCurves g_moveCurves = movementCurves();
}

// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x96a60, 0x96ab1) (81 bytes), queue symbol provisional_sub_96a60.
// Computes Euclidean distance from a 2D short point to the center of an AI grid cell.
// Profile: vc42-squad.

#include <math.h>

struct AiPlanGrid {
    unsigned char unknown00[0x2c];
    int cellSize;               // +0x2c
};

struct AiPlanPoint {
    unsigned char unknown00[0x04];
    short x;                    // +0x04
    short y;                    // +0x06
};

struct AiGridCell {
    unsigned char unknown00[0x44];
    short cellX;                // +0x44
    short cellY;                // +0x46
};

extern "C" double __fastcall AiSquadPlan_DistanceToCellCenter(
    const AiPlanGrid *grid,
    const AiPlanPoint *point,
    const AiGridCell *cell)
{
    int cellSize = grid->cellSize;
    int halfCell = cellSize / 2;
    int centerX = cell->cellX * cellSize + halfCell;
    int centerY = cell->cellY * cellSize + halfCell;
    int dx = point->x - centerX;
    int dy = point->y - centerY;
    return sqrt((double)(dx * dx + dy * dy));
}

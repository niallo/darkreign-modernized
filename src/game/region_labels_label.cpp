// Independent reconstruction from GOG 2.1.0.46 decoded RVA 0x5b6a0.
// Provisional matrix/argument names; no source-level identity is inferred.
#include "nrutil.h"
extern "C" void __fastcall RegionLabels_Assign(unsigned short **, int, int, int);
// Keep the inclusive bounds in their natural matrix roles at release.
// Reversing helper parameter order tests lifetime scheduling, not matrix semantics.
static inline void ReleaseLabelCopy(unsigned short **copy, int lastColumn, int lastRow) {
    NR_FreeWordMatrix(copy, 0, lastRow, 0, lastColumn);
}
extern "C" unsigned short **__fastcall RegionLabels_Label(
    unsigned short **matrix, int minVal, int maxVal, int shapeFilter,
    int height, int width) {
    int y;
    int lastColumn = width - 1;
    int lastRow = height - 1;
    unsigned short **copy = NR_AllocateWordMatrix(0, lastRow, 0, lastColumn);
    unsigned short **labels = NR_AllocateWordMatrix(0, lastRow, 0, lastColumn);
    {
        int x;
        for (y = 0; y < height; ++y)
            for (x = 0; x < width; ++x)
                copy[y][x] = matrix[y][x];
    }
    {
        int x;
    for (y = 0; y < height; ++y)
        for (x = 0; x < width; ++x) {
            if (copy[y][x] >= minVal && copy[y][x] <= maxVal)
                labels[y][x] = 2001;
            else
                labels[y][x] = 0;
        }
    }
    RegionLabels_Assign(labels, shapeFilter, height, width);
    ReleaseLabelCopy(copy, lastColumn, lastRow);
    return labels;
}

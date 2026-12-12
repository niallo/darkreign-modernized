// GOG 2.1.0.46 DKREIGN.EXE decoded [0x94970, 0x94a40) (208 bytes).
// Queue symbol: provisional_sub_94970.
// Nrutil.c 4-byte-element 2D matrix allocator (NR_Matrix).
// Allocates a row-pointer array for [firstRow..lastRow] and each row for
// [firstColumn..lastColumn] with 4-byte elements (float), biasing each pointer
// by its lower bound.

#include "game_error.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size); // RVA 0x26220 (@Game_Allocate@4)
}

static inline void reportRuntimeError(const char *message) {
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Nrutil.c";
    g_errorLine = 31;
    Game_Error(4, "Run-Time Error : [%s]", message);
}

extern "C" float **__fastcall NR_Matrix(int firstRow, int lastRow,
                                        int firstColumn, int lastColumn) {
    float **matrix = static_cast<float **>(
        Game_Allocate((lastRow - firstRow + 1) * sizeof(float *)));
    if (!matrix)
        reportRuntimeError("allocation failure 1 in matrix()");
    matrix -= firstRow;

    for (int row = firstRow; row <= lastRow; ++row) {
        matrix[row] = static_cast<float *>(
            Game_Allocate((lastColumn - firstColumn + 1) * sizeof(float)));
        if (!matrix[row])
            reportRuntimeError("allocation failure 2 in NR_Matrix()");
        matrix[row] -= firstColumn;
    }
    return matrix;
}

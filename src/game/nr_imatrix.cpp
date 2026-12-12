// Retail RVA 0x94be0 (208 B, [0x94be0, 0x94cb0)), D:\Dev\Projects\DarkReign\Nrutil.c
// Legacy binding to rename/consolidate: @provisional_allocate_94be0@16 -> @NR_Imatrix@16.

#include "game_error.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
}

static inline void reportRuntimeError(const char *message) {
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Nrutil.c";
    g_errorLine = 31;
    Game_Error(4, "Run-Time Error : [%s]", message);
}

extern "C" int **__fastcall NR_Imatrix(int firstRow, int lastRow,
                                       int firstColumn, int lastColumn) {
    int **matrix = static_cast<int **>(
        Game_Allocate((lastRow - firstRow + 1) * sizeof(int *)));
    if (!matrix)
        reportRuntimeError("allocation failure 1 in NR_Imatrix()");
    matrix -= firstRow;

    for (int row = firstRow; row <= lastRow; ++row) {
        matrix[row] = static_cast<int *>(
            Game_Allocate((lastColumn - firstColumn + 1) * sizeof(int)));
        if (!matrix[row])
            reportRuntimeError("allocation failure 2 in NR_Imatrix()");
        matrix[row] -= firstColumn;
    }
    return matrix;
}

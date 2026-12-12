// GOG 2.1.0.46 DKREIGN.EXE [0x94b10, 0x94be0) (208 B)
// Queue symbol: provisional_sub_94b10
// Source unit: D:\Dev\Projects\DarkReign\Nrutil.c

#include "game_error.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
}

static inline void reportRuntimeError(const char *message) {
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Nrutil.c";
    g_errorLine = 31;
    Game_Error(4, "Run-Time Error : [%s]", message);
}

extern "C" double **__fastcall NR_Dmatrix(int firstRow, int lastRow,
                                          int firstColumn, int lastColumn) {
    double **matrix = static_cast<double **>(
        Game_Allocate((lastRow - firstRow + 1) * sizeof(double *)));
    if (!matrix)
        reportRuntimeError("allocation failure 1 in NR_Dmatrix()");
    matrix -= firstRow;

    for (int row = firstRow; row <= lastRow; ++row) {
        matrix[row] = static_cast<double *>(
            Game_Allocate((lastColumn - firstColumn + 1) * sizeof(double)));
        if (!matrix[row])
            reportRuntimeError("allocation failure 2 in NR_Dmatrix()");
        matrix[row] -= firstColumn;
    }
    return matrix;
}

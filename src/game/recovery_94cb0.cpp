// Retail RVA 0x94cb0 (190 B, [0x94cb0, 0x94d6e)), D:\Dev\Projects\DarkReign\Nrutil.c
// Queue symbol: provisional_sub_94cb0 -> @NR_Cmatrix@16

#include "game_error.h"
#include "retail_strings.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
extern char g_nrCmatrixAllocFail1[];
extern char g_nrCmatrixAllocFail2[];
}

static inline void reportRuntimeError(const char *message) {
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Nrutil.c";
    g_errorLine = 31;
    Game_Error(4, "Run-Time Error : [%s]", message);
}

extern "C" char **__fastcall NR_Cmatrix(int firstRow, int lastRow,
                                        int firstColumn, int lastColumn) {
    char **matrix = static_cast<char **>(
        Game_Allocate((lastRow - firstRow + 1) * sizeof(char *)));
    if (!matrix)
        reportRuntimeError(
            DR_STR(g_nrCmatrixAllocFail1, "allocation failure 1 in NR_Cmatrix()"));
    matrix -= firstRow;

    for (int row = firstRow; row <= lastRow; ++row) {
        matrix[row] = static_cast<char *>(
            Game_Allocate((lastColumn - firstColumn + 1) * sizeof(char)));
        if (!matrix[row])
            reportRuntimeError(
                DR_STR(g_nrCmatrixAllocFail2, "allocation failure 2 in NR_Cmatrix()"));
        matrix[row] -= firstColumn;
    }
    return matrix;
}

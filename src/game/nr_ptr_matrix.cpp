// Retail RVA 0x94a40 (208 B, [0x94a40, 0x94b10))
// Source unit: D:\Dev\Projects\DarkReign\Nrutil.c
// Queue/binding symbol: @NR_Ptr_Matrix@16

#include "game_error.h"
#include "retail_strings.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
extern char g_nrPtrMatrixAllocFail1[]; // RVA 0x1f2180 ("allocation failure 1 in matrix()")
}

static inline void reportRuntimeError(const char *message) {
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Nrutil.c";
    g_errorLine = 31;
    Game_Error(4, "Run-Time Error : [%s]", message);
}

extern "C" void ***__fastcall NR_Ptr_Matrix(int firstRow, int lastRow,
                                            int firstColumn, int lastColumn) {
    void ***matrix = static_cast<void ***>(
        Game_Allocate((lastRow - firstRow + 1) * sizeof(void **)));
    if (!matrix)
        reportRuntimeError(DR_STR(g_nrPtrMatrixAllocFail1, "allocation failure 1 in matrix()"));
    matrix -= firstRow;

    for (int row = firstRow; row <= lastRow; ++row) {
        matrix[row] = static_cast<void **>(
            Game_Allocate((lastColumn - firstColumn + 1) * sizeof(void *)));
        if (!matrix[row])
            reportRuntimeError("allocation failure 2 in NR_Ptr_Matrix()");
        matrix[row] -= firstColumn;
    }
    return matrix;
}

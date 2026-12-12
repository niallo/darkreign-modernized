#include "game_error.h"

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
}

static inline void releaseAllocation(void *address) {
    Game_FreeSlot(&address);
}

extern "C" void __fastcall NR_FreeAllocation(void *address) {
    releaseAllocation(address);
}

static inline void reportRuntimeError(const char *message) {
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Nrutil.c";
    g_errorLine = 31;
    Game_Error(4, "Run-Time Error : [%s]", message);
}

extern "C" void __fastcall NR_Error(const char *message) {
    reportRuntimeError(message);
}

extern "C" unsigned short *__fastcall NR_Svector(int first, int last) {
    unsigned short *vector = static_cast<unsigned short *>(Game_Allocate((last - first + 1) * sizeof(unsigned short)));
    if (!vector)
        reportRuntimeError("allocation failure in NR_Svector()");
    return vector - first;
}

extern "C" void *__fastcall NR_ptr_vector(int first, int last) {
    void **vector = static_cast<void **>(Game_Allocate((last - first + 1) * sizeof(void *)));
    if (!vector)
        reportRuntimeError("allocation failure in NR_ptr_vector()");
    return vector - first;
}

#include "nrutil.h"

extern "C" unsigned short **__fastcall NR_AllocateWordMatrix(int firstRow, int lastRow,
                                                            int firstColumn, int lastColumn) {
    unsigned short **matrix = static_cast<unsigned short **>(
        Game_Allocate((lastRow - firstRow + 1) * sizeof(unsigned short *)));
    if (!matrix)
        reportRuntimeError("allocation failure 1 in NR_Cmatrix()");
    matrix -= firstRow;

    for (int row = firstRow; row <= lastRow; ++row) {
        matrix[row] = static_cast<unsigned short *>(
            Game_Allocate((lastColumn - firstColumn + 1) * sizeof(unsigned short)));
        if (!matrix[row])
            reportRuntimeError("allocation failure 2 in NR_Cmatrix()");
        matrix[row] -= firstColumn;
    }
    return matrix;
}

// Provisional name; the diagnostic identifies the operation, not its original symbol.
// Four-byte row elements are observed; float is a provisional element type.
extern "C" float **__fastcall provisional_Nrutil_c_routine_at_0x94e40(
    float **matrix, int firstRow, int lastRow, int firstColumn, int lastColumn,
    int newFirstRow, int newFirstColumn) {
    float **view = static_cast<float **>(
        Game_Allocate((lastRow - firstRow + 1) * sizeof(float *)));
    if (!view)
        reportRuntimeError("allocation failure in submatrix()");
    view -= newFirstRow;
    for (int row = firstRow, newRow = newFirstRow; row <= lastRow; ++row, ++newRow)
        view[newRow] = matrix[row] + firstColumn - newFirstColumn;
    return view;
}

extern "C" void __fastcall NR_FreeSvector(unsigned short *vector, int first, int) {
    releaseAllocation(vector + first);
}

extern "C" void __fastcall NR_FreePointerVector(void *vector, int first, int) {
    releaseAllocation(static_cast<void **>(vector) + first);
}

extern "C" void __fastcall NR_FreeWordMatrix(unsigned short **matrix, int firstRow, int lastRow,
                                            int firstColumn, int) {
    for (int row = lastRow; row >= firstRow; --row) {
        releaseAllocation(matrix[row] + firstColumn);
    }
    releaseAllocation(matrix + firstRow);
}

// Provisional identity: retail name and precise four-byte element type unknown.
extern "C" int *__fastcall provisional_Nrutil_c_routine_at_0x94880(int first, int last) {
    int *vector = static_cast<int *>(Game_Allocate((last - first + 1) * sizeof(int)));
    if (!vector)
        reportRuntimeError("allocation failure in NR_Ivector()");
    return vector - first;
}

// Provisional name and scalar type. Retail establishes a four-byte element
// allocation and index bias; no caller establishes the original element type.
extern "C" unsigned long *__fastcall provisional_Nrutil_c_routine_at_0x94790(int first, int last) {
    unsigned long *vector = static_cast<unsigned long *>(
        Game_Allocate((last - first + 1) * sizeof(unsigned long)));
    if (!vector)
        reportRuntimeError("allocation failure in NR_Vector()");
    return vector - first;
}

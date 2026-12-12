// GOG 2.1.0.46 DKREIGN.EXE decoded [0x94ff0, 0x95042) (82 bytes).
// Nrutil.c 4-byte-element 2D matrix deallocator (Numerical Recipes free_matrix /
// free_imatrix family; frees each row from lastRow down to firstRow, then frees
// the row-pointer array).
// Legacy binding to rename: @routine_94ff0@20 -> @NR_FreeMatrix@20.

extern "C" {
void __fastcall Game_FreeSlot(void *slot); // RVA 0x262e0 (@Game_FreeSlot@4)
}

static inline void releaseAllocation(void *address)
{
    Game_FreeSlot(&address);
}

extern "C" void __fastcall NR_FreeMatrix(float **matrix, int firstRow, int lastRow,
                                         int firstColumn, int)
{
    for (int row = lastRow; row >= firstRow; --row) {
        releaseAllocation(matrix[row] + firstColumn);
    }
    releaseAllocation(matrix + firstRow);
}

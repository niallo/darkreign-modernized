// GOG 2.1.0.46 DKREIGN.EXE decoded [0x950b0, 0x95102) (82 bytes).
// Nrutil.c 4-byte-element 2D matrix deallocator (Numerical Recipes free_imatrix /
// free_matrix family; used by Grassfire grid cleanup). Frees each row from
// lastRow down to firstRow, then frees the row-pointer array.
// Existing semantic binding: @Grassfire_FreeGrid@20.
// Legacy placeholder bindings at this RVA: @provisional_sub_950b0@20, @routine_950b0@20.

extern "C" {
void __fastcall Game_FreeSlot(void *slot); // RVA 0x262e0 (@Game_FreeSlot@4)
}

static inline void releaseAllocation(void *address)
{
    Game_FreeSlot(&address);
}

extern "C" void __fastcall Grassfire_FreeGrid(int **matrix, int firstRow, int lastRow,
                                              int firstColumn, int)
{
    for (int row = lastRow; row >= firstRow; --row) {
        releaseAllocation(matrix[row] + firstColumn);
    }
    releaseAllocation(matrix + firstRow);
}

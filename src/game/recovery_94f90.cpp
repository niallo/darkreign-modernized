// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x94f90, 0x94fe2) (82 bytes), queue symbol provisional_sub_94f90.
// Nrutil.c 4-byte-element 2D matrix deallocator (frees each row from lastRow down to
// firstRow, then frees the row-pointer array).
// Profile: vc42-squad.

extern "C" {
void __fastcall Game_FreeSlot(void *slot); // RVA 0x262e0 (@Game_FreeSlot@4)
}

static inline void releaseAllocation(void *address)
{
    Game_FreeSlot(&address);
}

extern "C" void __fastcall NR_FreePtrMatrix(void ***matrix, int firstRow, int lastRow,
                                            int firstColumn, int)
{
    for (int row = lastRow; row >= firstRow; --row) {
        releaseAllocation(matrix[row] + firstColumn);
    }
    releaseAllocation(matrix + firstRow);
}

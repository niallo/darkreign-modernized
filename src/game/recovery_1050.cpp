/*
 * Retail RVA: 0x1050 (size 109 B)
 * Queue symbol: provisional_sub_1050
 * Semantic name: VectorTable_Free
 *
 * Frees a 2-level Numerical Recipes vector table: each non-NULL row is freed
 * via NR_FreeSvector(row->values, 0, row->count - 1) and Game_FreeSlot(&table->rows[i]),
 * followed by NR_FreePointerVector(table->rows, 0, table->count - 1) and
 * Game_FreeSlot(&table).
 */

extern "C" {

struct SvectorRow {
    int count;
    short* values;
};

struct SvectorTable {
    int count;
    SvectorRow** rows;
};

void __fastcall NR_FreeSvector(short* values, int low, int high);
void __fastcall NR_FreePointerVector(void* ptrs, int low, int high);
void __fastcall Game_FreeSlot(void* slotPtr);

void __fastcall VectorTable_Free(SvectorTable* table)
{
    int index;

    for (index = 0; index < table->count; index++) {
        SvectorRow* row = table->rows[index];
        if (row != 0) {
            NR_FreeSvector(row->values, 0, row->count - 1);
            Game_FreeSlot(&table->rows[index]);
        }
    }

    NR_FreePointerVector(table->rows, 0, table->count - 1);
    Game_FreeSlot(&table);
}

}

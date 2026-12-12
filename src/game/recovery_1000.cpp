/*
 * Recovery unit for retail RVA 0x1000 (size 67 bytes).
 * Queue symbol: provisional_sub_1000
 * Semantic name: PtrTable_Create
 *
 * Allocates a pointer table header (8 bytes: count, entries pointer),
 * allocates an NR_ptr_vector(0, count - 1), and populates each entry
 * with an 8-byte allocation via Game_Allocate(8).
 */

extern "C" {
void *__fastcall Game_Allocate(int size);
void **__fastcall NR_ptr_vector(int lowIndex, int highIndex);
}

struct PtrTableEntry {
    void *first;
    void *second;
};

struct PtrTable {
    int count;
    void **entries;
};

extern "C" PtrTable *__fastcall PtrTable_Create(int count) {
    PtrTable *table = (PtrTable *)Game_Allocate(sizeof(PtrTable));
    table->count = count;
    table->entries = NR_ptr_vector(0, count - 1);
    for (int i = 0; i < count; ++i) {
        table->entries[i] = Game_Allocate(sizeof(PtrTableEntry));
    }
    return table;
}

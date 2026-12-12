/*
 * Recovery unit for GOG 2.1.0.46 DKREIGN.EXE RVA 0x182b80 (size 117 bytes).
 * Queue symbol: provisional_sub_182b80
 */

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
}

struct ValueTable {
    unsigned char kind;
    unsigned char pad01[3];
    unsigned int values[32];
    int primaryIndex;
    int secondaryIndex;
    int stateFlag;
    int count;
    unsigned int secondary[32];
    int tailValue;
};

extern "C" ValueTable *__fastcall Control_CreateValueTable(const unsigned int *sourceValues, int count) {
    ValueTable *table = (ValueTable *)Game_Allocate(sizeof(ValueTable));
    if (!table) {
        return 0;
    }

    int i;
    for (i = 0; i < 32; ++i) {
        table->secondary[i] = 0;
    }
    table->count = count;
    table->tailValue = 0;

    for (i = 0; i < count; ++i) {
        table->kind = 2;
        table->primaryIndex = -1;
        table->stateFlag = 0;
        table->secondaryIndex = -1;
        table->values[i] = sourceValues[i];
    }

    return table;
}

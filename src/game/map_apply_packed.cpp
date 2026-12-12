// GOG Map.c candidate. Field and helper names are provisional.


struct ProvisionalCell {
    unsigned short leading[2];
    unsigned short corner : 4;
    unsigned short field4 : 2;
    unsigned short field6 : 3;
    unsigned short field9 : 3;
    unsigned short reserved : 4;
    unsigned char middle[5];
    unsigned char rowMask;
    unsigned short flags;
};
typedef char CheckCellSize[sizeof(ProvisionalCell) == 14 ? 1 : -1];

extern "C" {
extern int g_mapWidth, g_mapHeight;
extern const char retail_source_path_001d3e84[], retail_source_path_001d3ec4[],
                  retail_source_path_001d3f24[];
ProvisionalCell *__fastcall Line_MapElementAt(int, int, const char *, int);
void __fastcall provisional_sub_3cb80(int, int, int);
}

static inline int inBounds(int x, int y) {
    return x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight;
}

static inline int cellState(const ProvisionalCell *cell) {
    return !cell->corner || (cell->flags & 0x3e0) != 0x3e0;
}

static inline void updateRow(int x, int y, int state) {
    int first = x - 7;
    if (first < 0)
        first = 0;
    unsigned char mask = 1 << (x - first);
    unsigned char value = state << (x - first);
    ProvisionalCell *cell = Line_MapElementAt(first, y, retail_source_path_001d3e84, 127);
    for (; first <= x; ++first, ++cell) {
        cell->rowMask = (cell->rowMask & ~mask) | value;
        value >>= 1;
        mask >>= 1;
    }
}

static inline void updateCorner(int x, int y, unsigned corner, int last) {
    if (inBounds(x, y)) {
        ProvisionalCell *cell = Line_MapElementAt(x, y, retail_source_path_001d3ec4, 167);
        int before = cellState(cell);
        cell->corner = corner;
        int after = cellState(cell);
        if (before != after) {
            if (last)
                provisional_sub_3cb80(x, y, after);
            else
                updateRow(x, y, after);
        }
    }
}

struct ProvisionalPackedCell {
    unsigned topLeft : 4;
    unsigned topRight : 4;
    unsigned bottomRight : 4;
    unsigned bottomLeft : 4;
    unsigned field4 : 2;
    unsigned field6 : 3;
    unsigned field9 : 3;
    unsigned reserved : 8;
};

// VC4.2 lays out this four-byte argument low bits first. The first corner
// reads its low word, then the destination bitfield truncates it to four bits.
union PackedInput {
    ProvisionalPackedCell fields;
    unsigned short halves[2];
};
extern "C" void __fastcall provisional_sub_3c700(int x, int y, PackedInput packed) {
    if (!inBounds(x, y))
        return;
    int right = x + 1 < g_mapWidth ? x + 1 : x;
    int bottom = y + 1 < g_mapHeight ? y + 1 : y;
    ProvisionalCell *cell = Line_MapElementAt(x, y, retail_source_path_001d3f24, 215);
    cell->field4 = packed.fields.field4;
    cell->field6 = packed.fields.field6;
    cell->field9 = packed.fields.field9;
    updateCorner(x, y, packed.halves[0], 0);
    if (right > x)
        updateCorner(right, y, packed.fields.topRight, 0);
    if (right > x && bottom > y)
        updateCorner(right, bottom, packed.fields.bottomRight, 0);
    if (bottom > y)
        updateCorner(x, bottom, packed.fields.bottomLeft, 1);
}

// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x3e250, 0x3e301) (177 bytes).
// Queue symbol: @provisional_sub_3e250@4 (MapView HVA animation slot release).
// Semantic name: MapView_ReleaseHvaEntry.
// Reconstructed from decoded retail disassembly and operand ledger.

struct MapHvaEntry {
    int slot;
    unsigned char frame;
    unsigned char timer;
    unsigned char pad[2];
};

union MapTileCornerCode {
    unsigned value;
    struct {
        unsigned topLeft : 4;
        unsigned topRight : 4;
        unsigned bottomRight : 4;
        unsigned bottomLeft : 4;
        unsigned mode : 2;
        unsigned variation : 3;
        unsigned animFrame : 3;
    } bits;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int g_mapViewColumns;
extern int g_mapViewRows;
extern int g_mapViewLeft;
extern int g_mapViewTop;
extern MapHvaEntry g_mapHvaEntries[];
extern unsigned char g_mapViewTileFlags[20 * 20];
extern int g_mapIdLookup[400];

MapTileCornerCode __fastcall provisional_sub_3cbf0(int x, int y);
}

static inline int Map_InBounds(int x, int y) {
    return x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight;
}

extern "C" void __fastcall MapView_ReleaseHvaEntry(int hvaIndex) {
    int slot = g_mapHvaEntries[hvaIndex].slot;
    int col = slot % 20;
    int row = slot / 20;

    if (col < g_mapViewColumns && row < g_mapViewRows) {
        col -= g_mapViewLeft % 20;
        row -= g_mapViewTop % 20;
        if (col < 0) {
            col += 20;
        }
        if (row < 0) {
            row += 20;
        }

        col += g_mapViewLeft;
        row += g_mapViewTop;
        if (Map_InBounds(col, row)) {
            MapTileCornerCode code = provisional_sub_3cbf0(col, row);
            if (!(code.value & 0xff) && !(code.value & 0xff00)) {
                g_mapViewTileFlags[slot] = 0x80;
            }
        }
    }

    g_mapIdLookup[slot] = -1;
}

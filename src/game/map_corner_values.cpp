// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include "map_element.h"

extern "C" {
extern int g_mapWidth, g_mapHeight;
char retail_source_path_001d3fc4[] = "D:\\Dev\\Projects\\DarkReign\\Map.c";
char retail_source_path_001d3fe4[] = "D:\\Dev\\Projects\\DarkReign\\Map.c";
char retail_source_path_001d4004[] = "D:\\Dev\\Projects\\DarkReign\\Map.c";
char retail_source_path_001d4024[] = "D:\\Dev\\Projects\\DarkReign\\Map.c";
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
}

union TileWord {
    unsigned short value;
    struct {
        unsigned short corner : 4;
        unsigned short field4 : 2;
        unsigned short field6 : 3;
        unsigned short field9 : 3;
    } bits;
};

union CornerValues {
    unsigned value;
    struct {
        unsigned nw : 4;
        unsigned ne : 4;
        unsigned se : 4;
        unsigned sw : 4;
        unsigned field4 : 2;
        unsigned field6 : 3;
        unsigned field9 : 3;
    } bits;
};

extern "C" CornerValues __fastcall provisional_sub_3cd80(int x, int y) {
    CornerValues result;
    TileWord tile;
    result.value = 0;
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight)
        return result;

    int east = x + 1 < g_mapWidth ? x + 1 : x;
    int south = y + 1 < g_mapHeight ? y + 1 : y;

    tile.value = Line_MapElementAt(x, y, retail_source_path_001d3fc4, 304)->words[3];
    result.bits.nw = tile.bits.corner;
    result.bits.field4 = tile.bits.field4;
    result.bits.field6 = tile.bits.field6;
    result.bits.field9 = tile.bits.field9;
    tile.value = Line_MapElementAt(east, y, retail_source_path_001d3fe4, 311)->words[3];
    result.bits.ne = tile.bits.corner;
    tile.value = Line_MapElementAt(east, south, retail_source_path_001d4004, 315)->words[3];
    result.bits.se = tile.bits.corner;
    tile.value = Line_MapElementAt(x, south, retail_source_path_001d4024, 319)->words[3];
    result.bits.sw = tile.bits.corner;
    return result;
}

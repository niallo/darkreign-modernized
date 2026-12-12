#include <string.h>
// GOG 2.1.0.46 DKREIGN.EXE RVA 0xadd0. Original name unknown.
extern "C" {
struct MapElement { unsigned short words[7]; };
extern int g_mapWidth, g_mapHeight;
extern unsigned char *g_paletteShadeTable;
extern const char retail_source_path_001c4e9c[];
extern unsigned terrain_offsets_add0[8];
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
unsigned __fastcall provisional_sub_3cd80(int x, int y);
unsigned __stdcall provisional_sub_19310(unsigned value);

// Adjacent Terrain.c accessor: independent reconstruction used as TU context control.
extern const char retail_source_path_001c4e78[];
unsigned __fastcall provisional_sub_3cbf0(int x, int y);
unsigned __fastcall Terrain_GetTileMinimapColor(int x, int y);

static inline unsigned terrainShadeValue(MapElement *element, unsigned offset) {
    unsigned flags = 0; memcpy(&flags, reinterpret_cast<unsigned char *>(element) + 8, sizeof(flags));
    return g_paletteShadeTable[terrain_offsets_add0[(flags & 0xe00000) >> 21] + offset];
}
unsigned __fastcall provisional_sub_add0(int x, int y) {
    if (x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight) {
        MapElement *element = Line_MapElementAt(x, y, retail_source_path_001c4e9c, 641);
        unsigned offset = provisional_sub_19310(provisional_sub_3cd80(x, y));
        return terrainShadeValue(element, offset);
    }
    return 0;
}
}

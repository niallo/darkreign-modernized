// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xad60,0xadca).
// Provisional names; callers establish two signed coordinates in ECX/EDX.
// Only the field at +8 is observed here; no complete record layout is claimed.
struct TerrainCellView {
    unsigned char unknown_0[8];
    unsigned long flags;
};
extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned char *g_paletteShadeTable;
extern int terrain_offsets_add0[8];
extern const char provisional_terrain_source_path[];
TerrainCellView *__fastcall Line_MapElementAt(int, int, const char *, int);
unsigned long __fastcall provisional_sub_3cbf0(int, int);
int __stdcall provisional_sub_19310(unsigned long);

int __fastcall Terrain_GetTileMinimapColor(int x, int y)
{
    if (x >= 0 && g_mapWidth > x && y >= 0 && g_mapHeight > y) {
        TerrainCellView *cell = Line_MapElementAt(x, y, provisional_terrain_source_path, 618);
        int shade = provisional_sub_19310(provisional_sub_3cbf0(x, y));
        return g_paletteShadeTable[terrain_offsets_add0[(cell->flags & 0xe00000UL) >> 21] + shade];
    }
    return 0;
}
}

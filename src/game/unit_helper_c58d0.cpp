// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (Build.c)
// RVA 0xc58d0, size 142 bytes [0xc58d0, 0xc595e)
// Queue symbol: provisional_sub_c58d0
// Sibling of Build_GetAtTile (0xc5970); converts pixel coordinates to tile
// coordinates via (coord + 12) / 24 and looks up any building occupying that tile.

#include "building_full.h"
#include "map_element.h"
#include "retail_strings.h"

typedef void (__fastcall *MapgridBuildingVisitFn)(Building *building, void *context);

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern char g_buildGetAtPixelSourceFilePath[];

MapElement *__fastcall Line_MapElementAt(int tileX, int tileY, const char *file, int line);
void __fastcall Build_CaptureFoundBuilding(Building *building, void *context);
void __fastcall Mapgrid_VisitBuildingsInRect(
    MapgridBuildingVisitFn visit,
    void *context,
    int left,
    int top,
    int right,
    int bottom);
}

static inline Building *__fastcall Build_GetAtTileInline(int tileX, int tileY) {
    Building *foundBuilding = 0;
    if (tileX < 0 || tileX >= g_mapWidth || tileY < 0 || tileY >= g_mapHeight) {
        return 0;
    }
    if ((Line_MapElementAt(
             tileX,
             tileY,
             DR_STR(g_buildGetAtPixelSourceFilePath, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
             1830)
             ->words[6] &
         0x3e0) == 0x3e0) {
        return 0;
    }
    Mapgrid_VisitBuildingsInRect(
        Build_CaptureFoundBuilding,
        &foundBuilding,
        tileX,
        tileY,
        tileX + 1,
        tileY + 1);
    return foundBuilding;
}

extern "C" Building *__fastcall Build_GetAtPixel(int pixelX, int pixelY) {
    return Build_GetAtTileInline((pixelX + 12) / 24, (pixelY + 12) / 24);
}

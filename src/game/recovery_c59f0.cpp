// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xc59f0, 0xc5a85) (149 bytes), profile vc42-squad, Build.c.
// Queue symbol: provisional_sub_c59f0.
// Finds a building at the given world coordinates (x, y) by converting to tile coordinates,
// checking the map element occupancy mask, and querying Mapgrid_VisitBuildingsInRect.

#include "retail_strings.h"

struct MapElement {
    unsigned char pad00[0x0c];
    unsigned short flags; // +0x0c
};

struct Building;

typedef int (__fastcall *MapgridBuildingVisitor)(Building *building, void *context);

extern "C" {
extern int g_mapWidth;  // RVA 0x1e5a7c
extern int g_mapHeight; // RVA 0x1e5a80
extern const char retail_source_path_001fafac[]; // RVA 0x1fafac: "D:\\Dev\\Projects\\DarkReign\\Build.c"

MapElement *__fastcall Line_MapElementAt(int tileX, int tileY, const char *file, int line); // RVA 0x6c9c0
int __fastcall Build_CaptureFoundBuilding(Building *building, void *context); // RVA 0xc5960
void __fastcall Mapgrid_VisitBuildingsInRect(
    MapgridBuildingVisitor callback,
    void *context,
    int minX,
    int minY,
    int maxX,
    int maxY); // RVA 0x1e660
}

extern "C" Building *__fastcall Build_FindBuildingAtWorldPos(int worldX, int worldY)
{
    Building *found = 0;
    int tileX = (worldX + 12) / 24;
    int tileY = (worldY + 12) / 24;

    if (tileX < 0 || tileX >= g_mapWidth || tileY < 0 || tileY >= g_mapHeight) {
        return 0;
    }

    MapElement *elem = Line_MapElementAt(
        tileX,
        tileY,
        DR_STR(retail_source_path_001fafac, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
        1858);
    if ((elem->flags & 0x3e0) != 0x60) {
        return 0;
    }

    Mapgrid_VisitBuildingsInRect(
        Build_CaptureFoundBuilding,
        &found,
        tileX,
        tileY,
        tileX + 1,
        tileY + 1);
    return found;
}

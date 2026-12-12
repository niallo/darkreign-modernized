// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xc5970, 0xc59ea) (122 B).
// Queue @Build_GetAtTile@8. Signed bounds, byte-offset 0x0c terrain category,
// then callback visitor over [x,x+1) by [y,y+1).
#include "map_element.h"
#include "retail_strings.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern const char g_buildGetAtPixelSourceFilePath[];
MapElement *__fastcall Line_MapElementAt(int, int, const char *, int);
void __fastcall Build_CaptureFoundBuilding(void *, void *);
void __fastcall Mapgrid_VisitBuildingsInRect(
    void (__fastcall *)(void *, void *), void *, int, int, int, int);

void *__fastcall Build_GetAtTile(int x, int y)
{
    void *building = 0;
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight) {
        return 0;
    }
    MapElement *element = Line_MapElementAt(
        x, y,
        DR_STR(g_buildGetAtPixelSourceFilePath, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
        1830);
    if ((element->words[6] & 0x3e0) == 0x3e0) {
        return 0;
    }
    Mapgrid_VisitBuildingsInRect(Build_CaptureFoundBuilding, &building, x, y, x + 1, y + 1);
    return building;
}
}

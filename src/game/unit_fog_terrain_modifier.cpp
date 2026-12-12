#include "map_element.h"
#include "unit.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
extern const char g_unitFogCondition[] = "u";
extern const char g_unitFogFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
extern const char g_unitFogTileFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c";
}

extern "C" int __fastcall Unit_FogTerrainModifier(SquadMember *unit) {
    if (!unit)
        Game_Assert(2319, g_unitFogFile, g_unitFogCondition);

    int height = Line_MapElementAt(unit->x, unit->y, g_unitFogTileFile, 2321)->words[6] & 31;
    switch (unit->field08) {
    case 0:
        return 16;
    case 1:
        return height + 1;
    case 2:
        return height + 1;
    case 3:
        return height + 1;
    case 4:
        return 0;
    }
    return height;
}

#include "unit.h"
#include "unit_type.h"

struct FogCoverage;
extern "C" {
int __fastcall Unit_FogTerrainModifier(SquadMember *unit);
void __fastcall Fog_AddCoverage(
    int x, int y, int radius, int terrainModifier, FogCoverage *coverage, int team);
}

extern "C" void __fastcall Fog_AddUnitCoverage(SquadMember *unit) {
    if (unit->flags & 0x40)
        Fog_AddCoverage(unit->x, unit->y, unit->type->seeingRange, Unit_FogTerrainModifier(unit),
                        reinterpret_cast<FogCoverage *>(unit->fogCoverageStorage), unit->teamIndex);
}

#include "building_full.h"

struct MapElement {
    unsigned short words[7];
};

namespace {

struct FogBuildingType {
    unsigned char unknown00[612];
    unsigned unknown224Low : 16;
    signed footprintWidth : 4;
    signed footprintHeight : 4;
    unsigned unknown224High : 8;
    unsigned unknown228;
    unsigned unknown22cLow : 8;
    signed terrainModifier : 4;
    unsigned unknown22cHigh : 20;
};

}

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
void __fastcall Fog_AddBuildingCoverageAt(
    int x, int y, int radius, int terrainModifier, FogCoverage *coverage, int team, Building *building);

extern int g_mapWidth;
extern int g_mapHeight;
extern const char g_fogAddBuildingCondition[] = "b";
extern const char g_fogAddBuildingFile[] = "D:\\Dev\\Projects\\DarkReign\\Fog.c";
extern const char g_fogTileLookupFile[] = "D:\\Dev\\Projects\\DarkReign\\Fog.c";
}

extern "C" void __fastcall Fog_AddBuildingCoverage(Building *building) {
    if (!building)
        Game_Assert(2042, g_fogAddBuildingFile, g_fogAddBuildingCondition);

    const FogBuildingType *type = reinterpret_cast<const FogBuildingType *>(building->type);
    int x = building->tileX + type->footprintWidth / 2;
    int y = building->tileY + type->footprintHeight / 2;
    int height = 0;
    if (x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight)
        height = Line_MapElementAt(x, y, g_fogTileLookupFile, 144)->words[6] & 31;

    Fog_AddBuildingCoverageAt(x, y, building->visionRange,
        type->terrainModifier + height,
        reinterpret_cast<FogCoverage *>(&building->visibilityState), building->team, building);
}

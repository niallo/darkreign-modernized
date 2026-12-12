// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE (Build.c)
// RVA 0xc5c50, size 2325 bytes [0xc5c50, 0xc6565)
// Symbol: @Build_CanPlaceBuilding@20
// Profile: vc42-squad

#include "building_full.h"
#include "map_element.h"
#include "retail_strings.h"

struct PlacementEffectCell {
    unsigned char code;
    unsigned char extra;
};

struct PlacementEffectMap {
    const char *spriteName;
    short width;
    short height;
    PlacementEffectCell *cells;
};

struct PlacementBuildingType {
    int headerTag;                         // 0
    void *buildEffects;                    // 8
    PlacementEffectMap *effectMap;         // 16
    char name[0x34];                       // 24
    unsigned char unknown40[612 - 76];     // -> 612
    unsigned int low224 : 16;              // 612
    signed int width : 4;
    signed int height : 4;
    unsigned int high224 : 8;
    unsigned char unknown228[700 - 616];   // -> 700
    unsigned int flags;                    // 700 (0x100 = bridge)
    int exclusionRadius;                   // 704
};

struct PlacementUnit {
    unsigned char unknown00[24];
    unsigned char team;                    // arm64: 24 (SquadMember::teamIndex)
    unsigned char unknown11[7];
    unsigned int flags;                    // arm64: 32 (SquadMember::flags)
};

typedef void (__fastcall *MapgridBuildingVisitFn)(Building *building, void *context);

extern "C" {
extern const char *g_errorFile;
extern int g_errorLine;
extern const char *g_reportFile;
extern int g_reportLine;
extern int g_mapWidth;
extern int g_mapHeight;
extern char g_buildGetAtPixelSourceFilePath[];
extern const char retail_source_path_001fafd0[];
extern const char retail_source_path_001fb008[];
extern const char retail_source_path_001fb04c[];
extern const char retail_source_path_001fb070[];
extern const char retail_source_path_001fb094[];
extern const char retail_source_path_001fb0b8[];
extern const char retail_source_path_001fb0dc[];
extern const char retail_source_path_001fb100[];
extern const char retail_source_path_001fb124[];
extern const char retail_source_path_001fb148[];
extern const char retail_source_path_001fb16c[];
extern const char retail_source_path_001fb190[];
extern const char retail_source_path_001fb1b4[];
extern const char retail_source_path_001fb1d8[];
extern const char g_buildNoEffectsFormat[];
extern const char g_buildIncorrectEffectSizeFormat[];
extern const char g_buildBridgeNotAdjacentMsg[];

void __cdecl Game_Error(int level, const char *format, ...);
void __cdecl Game_Report(int channel, const char *format, ...);
int __fastcall Map_IsInteriorTile(int tileX, int tileY);
PlacementUnit *__fastcall Unit_AtTile(int layer, int tileX, int tileY);
int __fastcall Fog_IsTileExplored(int tileX, int tileY, int team);
MapElement *__fastcall Line_MapElementAt(int tileX, int tileY, const char *file, int line);
void __fastcall Build_CaptureFoundBuilding(Building *building, void *context);
void __fastcall Mapgrid_VisitBuildingsInRect(
    MapgridBuildingVisitFn visit,
    void *context,
    int left,
    int top,
    int right,
    int bottom);
int __fastcall Input_IsScanCodeDown(int scanCode);
int __fastcall Build_HasNonAlliedBuildingInRadius(
    int team,
    PlacementBuildingType *buildingType,
    int tileX,
    int tileY,
    unsigned char *tileStatusGrid);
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

extern "C" int __fastcall Build_CanPlaceBuilding(
    PlacementUnit *builderUnit,
    PlacementBuildingType *buildingType,
    int originX,
    int originY,
    unsigned char *tileStatusGrid) {
    PlacementEffectMap *effectMap = buildingType->effectMap;
    if (!effectMap) {
        g_errorFile = DR_STR(retail_source_path_001fafd0, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_errorLine = 1980;
        Game_Error(4, DR_STR(g_buildNoEffectsFormat, "No effects for %s"), buildingType->name);
    }

    if (effectMap->width != buildingType->width ||
        effectMap->height != buildingType->height) {
        g_errorFile = DR_STR(retail_source_path_001fb008, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_errorLine = 1986;
        Game_Error(
            4,
            DR_STR(g_buildIncorrectEffectSizeFormat, "Incorrect effect size for %s"),
            buildingType->name);
    }

    int refElevation = -1;
    int canPlace = 1;
    int bridgeHasAnchor = 0;
    int bridgeHasWater = 0;
    int globalFailureCode = 0;
    PlacementEffectCell *effectCursor = effectMap->cells;

    for (int tileY = originY;
         tileY < originY + buildingType->height && !globalFailureCode;
         ++tileY) {
        for (int tileX = originX;
             tileX < originX + buildingType->width && !globalFailureCode;
             ++tileX) {
            if (!canPlace && !tileStatusGrid) {
                return 0;
            }

            unsigned char effectCode = effectCursor->code;
            effectCursor++;

            unsigned char *statusOut;
            if (tileStatusGrid) {
                statusOut = tileStatusGrid +
                            (tileY - originY) * buildingType->width +
                            (tileX - originX);
            }

            if (!Map_IsInteriorTile(tileX, tileY)) {
                globalFailureCode = 2;
                continue;
            }

            if (effectCode == 0x1f) {
                if (tileStatusGrid) {
                    *statusOut = 0;
                }
                continue;
            }

            PlacementUnit *groundUnit = Unit_AtTile(1, tileX, tileY);
            if (groundUnit && groundUnit != builderUnit) {
                if (tileStatusGrid) {
                    *statusOut = 3;
                }
                canPlace = 0;
                continue;
            }

            if (builderUnit && !Fog_IsTileExplored(tileX, tileY, builderUnit->team)) {
                if (tileStatusGrid) {
                    *statusOut = 4;
                }
                canPlace = 0;
                continue;
            }

            PlacementUnit *airUnit = Unit_AtTile(2, tileX, tileY);
            if (airUnit && airUnit != builderUnit && (airUnit->flags & 0x8)) {
                if (tileStatusGrid) {
                    *statusOut = 5;
                }
                canPlace = 0;
                continue;
            }

            if (buildingType->flags & 0x100) {
                if (refElevation == -1) {
                    refElevation =
                        Line_MapElementAt(
                            tileX,
                            tileY,
                            DR_STR(retail_source_path_001fb04c, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                            2068)
                            ->words[6] &
                        0x1f;
                } else if ((Line_MapElementAt(
                                tileX,
                                tileY,
                                DR_STR(retail_source_path_001fb070, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                                2071)
                                ->words[6] &
                            0x1f) != refElevation) {
                    if (tileStatusGrid) {
                        *statusOut = 7;
                    }
                    canPlace = 0;
                    continue;
                }

                if (!bridgeHasWater) {
                    bridgeHasWater |=
                        ((Line_MapElementAt(
                              tileX - 1,
                              tileY,
                              DR_STR(retail_source_path_001fb094, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                              2083)
                              ->words[2] &
                          0xf) == 0);
                }

                if (!bridgeHasAnchor) {
                    if (tileX == originX) {
                        bridgeHasAnchor |=
                            ((Line_MapElementAt(
                                  tileX - 1,
                                  tileY,
                                  DR_STR(retail_source_path_001fb0b8, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                                  2095)
                                  ->words[2] &
                              0xf) != 0);
                        if (!bridgeHasAnchor) {
                            Building *adjacent = Build_GetAtTileInline(tileX - 1, tileY);
                            if (adjacent) {
                                bridgeHasAnchor |= ((adjacent->type->flags & 0x100) >> 8);
                            }
                        }
                    } else if (originX + buildingType->width - tileX == 1) {
                        bridgeHasAnchor |=
                            ((Line_MapElementAt(
                                  tileX + 1,
                                  tileY,
                                  DR_STR(retail_source_path_001fb0dc, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                                  2103)
                                  ->words[2] &
                              0xf) != 0);
                        if (!bridgeHasAnchor) {
                            Building *adjacent = Build_GetAtTileInline(tileX + 1, tileY);
                            if (adjacent) {
                                bridgeHasAnchor |= ((adjacent->type->flags & 0x100) >> 8);
                            }
                        }
                    }

                    if (tileY == originY) {
                        bridgeHasAnchor |=
                            ((Line_MapElementAt(
                                  tileX,
                                  tileY - 1,
                                  DR_STR(retail_source_path_001fb100, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                                  2111)
                                  ->words[2] &
                              0xf) != 0);
                        if (!bridgeHasAnchor) {
                            Building *adjacent = Build_GetAtTileInline(tileX, tileY - 1);
                            if (adjacent) {
                                bridgeHasAnchor |= ((adjacent->type->flags & 0x100) >> 8);
                            }
                        }
                    } else if (originY + buildingType->height - tileY == 1) {
                        bridgeHasAnchor |=
                            ((Line_MapElementAt(
                                  tileX,
                                  tileY + 1,
                                  DR_STR(retail_source_path_001fb124, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                                  2119)
                                  ->words[2] &
                              0xf) != 0);
                        if (!bridgeHasAnchor) {
                            Building *adjacent = Build_GetAtTileInline(tileX, tileY + 1);
                            if (adjacent) {
                                bridgeHasAnchor |= ((adjacent->type->flags & 0x100) >> 8);
                            }
                        }
                    }
                }
            } else {
                if ((Line_MapElementAt(
                         tileX,
                         tileY,
                         DR_STR(retail_source_path_001fb148, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                         2130)
                         ->words[2] &
                     0xf) == 0) {
                    if (tileStatusGrid) {
                        *statusOut = 6;
                    }
                    canPlace = 0;
                    continue;
                }

                if (refElevation != -1) {
                    if ((Line_MapElementAt(
                             tileX,
                             tileY,
                             DR_STR(retail_source_path_001fb16c, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                             2140)
                             ->words[6] &
                         0x1f) != refElevation) {
                        if (tileStatusGrid) {
                            *statusOut = 7;
                        }
                        canPlace = 0;
                        continue;
                    }
                } else {
                    refElevation =
                        Line_MapElementAt(
                            tileX,
                            tileY,
                            DR_STR(retail_source_path_001fb190, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                            2149)
                            ->words[6] &
                        0x1f;
                }
            }

            if ((Line_MapElementAt(
                     tileX,
                     tileY,
                     DR_STR(retail_source_path_001fb1b4, "D:\\Dev\\Projects\\DarkReign\\Build.c"),
                     2154)
                     ->words[6] &
                 0x3e0) != 0x3e0) {
                if (tileStatusGrid) {
                    *statusOut = 8;
                }
                canPlace = 0;
            } else if (tileStatusGrid) {
                *statusOut = 1;
            }
        }
    }

    if ((buildingType->flags & 0x100) && (!bridgeHasAnchor || !bridgeHasWater)) {
        if (Input_IsScanCodeDown(0x36)) {
            g_reportFile = DR_STR(retail_source_path_001fb1d8, "D:\\Dev\\Projects\\DarkReign\\Build.c");
            g_reportLine = 2170;
            Game_Report(8, DR_STR(g_buildBridgeNotAdjacentMsg, "Bridge not adjacent to land or another bridge"));
        }
        globalFailureCode = 9;
    }

    if (globalFailureCode) {
        canPlace = 0;
        if (tileStatusGrid) {
            effectCursor = effectMap->cells;
            for (int tileY = originY; tileY < originY + buildingType->height; ++tileY) {
                for (int tileX = originX; tileX < originX + buildingType->width; ++tileX) {
                    unsigned char effectCode = effectCursor->code;
                    effectCursor++;
                    if (effectCode != 0x1f) {
                        tileStatusGrid[(tileY - originY) * buildingType->width + (tileX - originX)] =
                            (unsigned char)globalFailureCode;
                    }
                }
            }
        }
    }

    if (canPlace && buildingType->exclusionRadius && builderUnit) {
        if (Build_HasNonAlliedBuildingInRadius(
                builderUnit->team,
                buildingType,
                originX + buildingType->width / 2,
                originY + buildingType->height / 2,
                tileStatusGrid)) {
            canPlace = 0;
            if (tileStatusGrid) {
                for (int y = 0; y < buildingType->height; ++y) {
                    for (int x = 0; x < buildingType->width; ++x) {
                        tileStatusGrid[y * buildingType->width + x] = 10;
                    }
                }
            }
        }
    }

    return canPlace;
}

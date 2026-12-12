#include <string.h>
#include "game_error.h"

extern "C" {
extern char g_gameDirectory[260];
extern char terrainName[13];
extern char alternateRoot[260], terrainTiles[260], terrainPalette[260];
int __fastcall FindTerrainDirectory(const char *root, const char *config,
                                    const char *name, char *directory, unsigned capacity);
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                              const char *second, const char *name, const char *extension);

char expansionConfig[] = "packmnEx.cfg";
char expansionDirectoryExtension[] = "";
char expansionDirectoryName[] = "";
char expansionDirectorySecond[] = "";
char expansionDirectoryFirst[] = "";
char expansionTilesExtension[] = ".til";
char expansionTilesSecond[] = "";
char expansionTilesFirst[] = "";
char expansionPaletteExtension[] = ".pal";
char expansionPaletteSecond[] = "";
char expansionPaletteFirst[] = "";
char originalConfig[] = "packman.cfg";
char originalDirectoryExtension[] = "";
char originalDirectoryName[] = "";
char originalDirectorySecond[] = "";
char originalDirectoryFirst[] = "";
char originalTilesExtension[] = ".til";
char originalTilesSecond[] = "";
char originalTilesFirst[] = "";
char originalPaletteExtension[] = ".pal";
char originalPaletteSecond[] = "";
char originalPaletteFirst[] = "";
char terrainSourcePath[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char terrainMissingFormat[] = "Terrain [%s] not found";
}

extern "C" void __fastcall Tactics_SelectTerrain(const char *name) {
    char directory[260];
    if (FindTerrainDirectory(g_gameDirectory, expansionConfig, name, directory, sizeof(directory))) {
        strcpy(terrainName, name);
        Path_JoinParts(alternateRoot, directory, expansionDirectoryFirst, expansionDirectorySecond,
                       expansionDirectoryName, expansionDirectoryExtension);
        Path_JoinParts(terrainTiles, directory, expansionTilesFirst, expansionTilesSecond,
                       terrainName, expansionTilesExtension);
        Path_JoinParts(terrainPalette, directory, expansionPaletteFirst, expansionPaletteSecond,
                       terrainName, expansionPaletteExtension);
        return;
    }
    if (FindTerrainDirectory(g_gameDirectory, originalConfig, name, directory, sizeof(directory))) {
        strcpy(terrainName, name);
        Path_JoinParts(alternateRoot, directory, originalDirectoryFirst, originalDirectorySecond,
                       originalDirectoryName, originalDirectoryExtension);
        Path_JoinParts(terrainTiles, directory, originalTilesFirst, originalTilesSecond,
                       terrainName, originalTilesExtension);
        Path_JoinParts(terrainPalette, directory, originalPaletteFirst, originalPaletteSecond,
                       terrainName, originalPaletteExtension);
        return;
    }
    g_errorFile = terrainSourcePath;
    g_errorLine = 2395;
    Game_Error(4, terrainMissingFormat);
}

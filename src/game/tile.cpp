extern "C" {
unsigned char g_bypassTileVisibility = 0;
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned short **g_teamVisibleTiles[9];
}

extern "C" void __fastcall MapTile_SetVisibilityOverride(unsigned char bypass) {
    g_bypassTileVisibility = bypass;
}

extern "C" int __fastcall MapTile_IsVisible(int x, int y, int team) {
    if (g_bypassTileVisibility)
        return 1;
    if (x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight)
        return g_teamVisibleTiles[team][y][x] > 0x8000;
    return 0;
}

#include "packman.h"
#include "game_error.h"
#include <string.h>

struct PackmanFile;
extern "C" {
PackmanFile *__fastcall Packman_OpenFile(const char *, const PackClass *);
unsigned __fastcall Packman_ReadFile(void *, unsigned, PackmanFile *);
void __fastcall Packman_CloseFile(PackmanFile *);
void *__fastcall Game_Allocate(unsigned);
void __fastcall Tile_BuildMipLevels();

const PackClass *g_tilePackClass;
void *g_tileTextures[4][8][16];
unsigned char g_textureTags[8][16];
void *g_extraTextures[8][8];
void *g_nsTextures[4][64];
unsigned char g_nsTags[64];
void *g_tileMasks[4][64];
unsigned g_maskTags[64];
void *g_maskPixmaps[4];
unsigned g_tileWordA = 0xffffffffu, g_tileWordB = 0xffffffffu;
char retail_source_path_001c9c08[] = "D:\\Dev\\Projects\\DarkReign\\Tile.c";
char tile_text_001c9c2c[] = "Error opening tile info file %s";
char tile_text_001c9c4c[] = "TILE";
char retail_source_path_001c9c54[] = "D:\\Dev\\Projects\\DarkReign\\Tile.c";
char tile_text_001c9c78[] = "Invalid tile info file (id) [%s]";
char retail_source_path_001c9c9c[] = "D:\\Dev\\Projects\\DarkReign\\Tile.c";
char tile_text_001c9cc0[] = "texture";
char retail_source_path_001c9cc8[] = "D:\\Dev\\Projects\\DarkReign\\Tile.c";
char tile_text_001c9cec[] = "texture";
char retail_source_path_001c9cf4[] = "D:\\Dev\\Projects\\DarkReign\\Tile.c";
char tile_text_001c9d18[] = "nstexture";
char retail_source_path_001c9d24[] = "D:\\Dev\\Projects\\DarkReign\\Tile.c";
char tile_text_001c9d48[] = "mask";
char retail_source_path_001c9d50[] = "D:\\Dev\\Projects\\DarkReign\\Tile.c";
char tile_text_001c9d74[] = "mask pixmap";
char retail_source_path_001c9d80[] = "D:\\Dev\\Projects\\DarkReign\\Tile.c";
char tile_text_001c9da4[] = "Invalid file info file (version) [%s]";
}

static inline void errorLocation(const char *file, int line) {
    g_errorFile = file;
    g_errorLine = line;
}

extern "C" int __fastcall provisional_sub_18b70(const char *path) {
    char id[4];
    int version;
    int i, j, index;
    memset(g_tileTextures, 0, sizeof(g_tileTextures));
    memset(g_nsTextures, 0, sizeof(g_nsTextures));
    memset(g_tileMasks, 0, sizeof(g_tileMasks));
    memset(g_maskPixmaps, 0, sizeof(g_maskPixmaps));
    if (!*path)
        return 1;

    PackmanFile *file = Packman_OpenFile(path, g_tilePackClass);
    if (!file) {
        errorLocation(retail_source_path_001c9c08, 337);
        Game_Error(0, tile_text_001c9c2c, path);
    }
    Packman_ReadFile(id, sizeof(id), file);
    if (strncmp(id, tile_text_001c9c4c, sizeof(id))) {
        errorLocation(retail_source_path_001c9c54, 343);
        Game_Error(4, tile_text_001c9c78, path);
    }
    Packman_ReadFile(&version, sizeof(version), file);
    if (version != 0x240) {
        errorLocation(retail_source_path_001c9d80, 422);
        Game_Error(4, tile_text_001c9da4, path);
    } else {
        for (i = 0; i < 16; ++i) {
            for (j = 0; j < 8; ++j) {
                g_tileTextures[0][j][i] = Game_Allocate(576);
                if (!g_tileTextures[0][j][i]) {
                    errorLocation(retail_source_path_001c9c9c, 360);
                    Game_Error(3, tile_text_001c9cc0);
                }
                Packman_ReadFile(&g_textureTags[j][i], 1, file);
                Packman_ReadFile(g_tileTextures[0][j][i], 576, file);
            }
        }
        for (i = 0; i < 8; ++i) {
            for (j = 0; j < 8; ++j) {
                g_extraTextures[j][i] = Game_Allocate(576);
                if (!g_extraTextures[j][i]) {
                    errorLocation(retail_source_path_001c9cc8, 372);
                    Game_Error(3, tile_text_001c9cec);
                }
                Packman_ReadFile(g_extraTextures[j][i], 576, file);
            }
        }
        for (i = 0; i < 4; ++i) {
            for (j = 0; j < 16; ++j) {
                g_nsTextures[0][i * 16 + j] = Game_Allocate(576);
                if (!g_nsTextures[0][i * 16 + j]) {
                    errorLocation(retail_source_path_001c9cf4, 383);
                    Game_Error(3, tile_text_001c9d18);
                }
                Packman_ReadFile(&g_nsTags[i * 16 + j], 1, file);
                Packman_ReadFile(g_nsTextures[0][i * 16 + j], 576, file);
            }
        }
        index = 0;
        for (i = 0; i < 4; ++i) {
            for (j = 0; j < 16; ++j, ++index) {
                g_tileMasks[0][index] = Game_Allocate(2304);
                if (!g_tileMasks[0][index]) {
                    errorLocation(retail_source_path_001c9d24, 396);
                    Game_Error(3, tile_text_001c9d48);
                }
                Packman_ReadFile(&g_maskTags[index], 4, file);
                Packman_ReadFile(g_tileMasks[0][index], 2304, file);
            }
        }
        Tile_BuildMipLevels();
        for (i = 0; i < 4; ++i) {
            g_maskPixmaps[i] = Game_Allocate(576);
            if (!g_maskPixmaps[i]) {
                errorLocation(retail_source_path_001c9d50, 410);
                Game_Error(3, tile_text_001c9d74);
            }
            Packman_ReadFile(g_maskPixmaps[i], 576, file);
        }
        Packman_ReadFile(&g_tileWordA, 4, file);
        Packman_ReadFile(&g_tileWordB, 4, file);
    }
    Packman_CloseFile(file);
    return 1;
}

// Provisional identity: coordinate/team predicate at GOG DKREIGN.EXE RVA 0x1d080.
extern "C" unsigned short **g_teamHighVisibilityTiles[9];
extern "C" int __fastcall provisional_sub_1d080(int x, int y, int team) {
    if (g_bypassTileVisibility)
        return 1;
    if (x >= 0 && x < g_mapWidth && y >= 0 && y < g_mapHeight)
        return g_teamHighVisibilityTiles[team][y][x] > 0x8000;
    return 0;
}

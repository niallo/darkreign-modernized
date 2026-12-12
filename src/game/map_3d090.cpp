#include "file_io.h"
#include "game_error.h"
#include "map_element.h"
#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1)
struct SavedTile200 {
    unsigned int bits;
    unsigned char height;
    unsigned char pad[2];
};

struct SavedTile300 {
    unsigned short word;
    unsigned char height;
    unsigned char payload[3];
};
#pragma pack(pop)

struct MapHvaEntry {
    int tileIndex;
    unsigned char field4;
    unsigned char field5;
    unsigned short pad;
};

struct MapElementView {
    unsigned short words[2];
    unsigned short tileWord;
    unsigned short tileWordCopy;
    unsigned char payload[3];
    unsigned char coverage;
    unsigned short heightWord;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int g_mapViewMode;
extern int g_mapViewRedraw;
extern unsigned char g_mapViewTileFlags[20 * 20];
extern int g_mapIdLookup[20 * 20];
extern char g_graphicsPath[];
extern unsigned char g_mpFogOfWarDisabled;
extern unsigned char g_mpShroudDisabled;

// Unbound globals in .data / .bss (recorded in result.json missing_bindings)
extern int g_mapHvaState;
extern int g_mapHvaCount;
extern int g_mapHvaCursor;
extern int g_mapHvaActiveCount;
extern int g_mapHvaRate;
extern int g_mapHvaEnabled;
extern MapHvaEntry g_mapHvaEntries[80];
extern int g_customMapFlag;
extern int g_customMapWidth;
extern int g_customMapHeight;
extern int g_customMapHeightValue;
extern int g_customMapTerrainType;
extern int g_mapHvaOrder[20 * 20];

// Bound Map.c source-path copies in .data
extern const char retail_source_path_001d3e64[];
extern const char retail_source_path_001d4050[];
extern const char retail_source_path_001d4074[];
extern const char retail_source_path_001d40ac[];
extern const char retail_source_path_001d40e8[];
extern const char retail_source_path_001d4128[];
extern const char retail_source_path_001d4168[];
extern const char retail_source_path_001d4198[];
extern const char retail_source_path_001d41d8[];
extern const char retail_source_path_001d4204[];
extern const char retail_source_path_001d4234[];
extern const char retail_source_path_001d4274[];
extern const char retail_source_path_001d42a0[];
extern const char retail_source_path_001d42cc[];
extern const char retail_source_path_001d430c[];
extern const char retail_source_path_001d4350[];
extern const char retail_source_path_001d4370[];
extern const char retail_source_path_001d4390[];

// Unbound string literals in .data (recorded in result.json missing_bindings)
extern const char mapHvaAssertExpr[];
extern const char mapReadMode[];
extern const char mapOpenErrorFormat[];
extern const char mapInvalidIdFormat[];
extern const char mapInvalidVersionFormat[];
extern const char mapInvalidSizeFormat[];
extern const char mapAlloc200Message[];
extern const char mapInvalidData200Format[];
extern const char mapAlloc200OutMessage[];
extern const char mapAlloc210Message[];
extern const char mapInvalidData210Format[];
extern const char mapAlloc210OutMessage[];
extern const char mapAlloc300Message[];
extern const char mapInvalidData300Format[];
extern const char mapUnsupportedVersionFormat[];
extern const char mapFogEmptyExt[];
extern const char mapFogFileName[];
extern const char mapFogEmptySecond[];
extern const char mapFogEmptyFirst[];

// Bound callees
void *__fastcall Game_AllocateZeroed(int count, int size);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                               const char *second, const char *name, const char *extension);
void __fastcall Line_Initialize();
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
int __fastcall Random_NextClockSeeded(int limit);
void __fastcall provisional_sub_b9e0();
void __fastcall provisional_sub_1d290();

// Unbound callees (recorded in result.json missing_bindings)
void __fastcall PathSearch_Reset();
void __fastcall provisional_sub_bb70(int x, int y, int width, int height,
                                     int *outX, int *outY, int *outWidth, int *outHeight);
void __fastcall provisional_sub_caa0(int width, int height);
int __fastcall Tile_GetHvaRate();
int __fastcall Tile_GetHvaActiveCount();
void __fastcall Fog_Init(int mode, const char *path, int arg3, int arg4);
}

extern "C" int __fastcall provisional_sub_3d090(const char *path) {
    SavedTile300 *tiles = 0;
    int needLightInit = 1;

    if (g_customMapFlag) {
        g_mapWidth = g_customMapWidth;
        g_mapHeight = g_customMapHeight;
    } else {
        FILE *file = Game_FOpen(path, mapReadMode);
        if (!file) {
            g_errorFile = retail_source_path_001d4074;
            g_errorLine = 599;
            Game_Error(0, mapOpenErrorFormat, path);
        }

        unsigned int magic;
        fread(&magic, 4, 1, file);
        if (magic != 0x5f50414d) {
            g_errorFile = retail_source_path_001d40ac;
            g_errorLine = 606;
            Game_Error(4, mapInvalidIdFormat, path);
        }

        int version;
        fread(&version, 4, 1, file);
        if (version > 0x300) {
            g_errorFile = retail_source_path_001d40e8;
            g_errorLine = 613;
            Game_Error(4, mapInvalidVersionFormat, path);
        }

        int width, height;
        fread(&width, 4, 1, file);
        fread(&height, 4, 1, file);
        if (width <= 0 || height <= 0) {
            g_errorFile = retail_source_path_001d4128;
            g_errorLine = 623;
            Game_Error(4, mapInvalidSizeFormat, path);
        }

        g_mapWidth = width;
        g_mapHeight = height;

        switch (version) {
        case 0x200: {
            SavedTile200 *oldTiles = (SavedTile200 *)Game_AllocateZeroed(g_mapHeight * g_mapWidth, sizeof(SavedTile200));
            if (!oldTiles) {
                g_errorFile = retail_source_path_001d4168;
                g_errorLine = 639;
                Game_Error(3, mapAlloc200Message);
            }
            size_t count = (size_t)(g_mapHeight * g_mapWidth);
            if (fread(oldTiles, sizeof(SavedTile200), count, file) != count) {
                g_errorFile = retail_source_path_001d4198;
                g_errorLine = 644;
                Game_Error(4, mapInvalidData200Format, path);
            }
            tiles = (SavedTile300 *)Game_AllocateZeroed(g_mapHeight * g_mapWidth, sizeof(SavedTile300));
            if (!tiles) {
                g_errorFile = retail_source_path_001d41d8;
                g_errorLine = 649;
                Game_Error(3, mapAlloc200OutMessage);
            }
            int total = g_mapHeight * g_mapWidth;
            for (int i = 0; i < total; ++i) {
                tiles[i].height = oldTiles[i].height;
                tiles[i].payload[0] = 0;
                tiles[i].payload[1] = 0;
                tiles[i].payload[2] = 0;
                unsigned int bits = oldTiles[i].bits;
                unsigned short w = tiles[i].word;
                w = (unsigned short)((w & 0xfff0u) | (bits & 0x7u));
                w = (unsigned short)((w & ~0x0030u) | (((bits >> 12) << 4) & 0x0030u));
                w = (unsigned short)((w & ~0x01c0u) | (((bits >> 14) << 6) & 0x01c0u));
                w = (unsigned short)((w & ~0x0e00u) | (((bits >> 17) << 9) & 0x0e00u));
                tiles[i].word = (unsigned short)(w & 0x0fffu);
            }
            Game_FreeSlot(&oldTiles);
            break;
        }
        case 0x210: {
            SavedTile200 *oldTiles = (SavedTile200 *)Game_AllocateZeroed(g_mapHeight * g_mapWidth, sizeof(SavedTile200));
            if (!oldTiles) {
                g_errorFile = retail_source_path_001d4204;
                g_errorLine = 679;
                Game_Error(3, mapAlloc210Message);
            }
            size_t count = (size_t)(g_mapHeight * g_mapWidth);
            if (fread(oldTiles, sizeof(SavedTile200), count, file) != count) {
                g_errorFile = retail_source_path_001d4234;
                g_errorLine = 684;
                Game_Error(4, mapInvalidData210Format, path);
            }
            tiles = (SavedTile300 *)Game_AllocateZeroed(g_mapHeight * g_mapWidth, sizeof(SavedTile300));
            if (!tiles) {
                g_errorFile = retail_source_path_001d4274;
                g_errorLine = 689;
                Game_Error(3, mapAlloc210OutMessage);
            }
            int total = g_mapHeight * g_mapWidth;
            for (int i = 0; i < total; ++i) {
                tiles[i].height = oldTiles[i].height;
                tiles[i].payload[0] = 0;
                tiles[i].payload[1] = 0;
                tiles[i].payload[2] = 0;
                unsigned int bits = oldTiles[i].bits;
                unsigned short w = tiles[i].word;
                w = (unsigned short)((w & 0xfff0u) | (bits & 0x0fu));
                w = (unsigned short)((w & ~0x0030u) | (((bits >> 16) << 4) & 0x0030u));
                w = (unsigned short)((w & ~0x01c0u) | (((bits >> 18) << 6) & 0x01c0u));
                w = (unsigned short)((w & ~0x0e00u) | (((bits >> 21) << 9) & 0x0e00u));
                tiles[i].word = (unsigned short)(w & 0x0fffu);
            }
            Game_FreeSlot(&oldTiles);
            break;
        }
        case 0x300: {
            int headerWord;
            fread(&headerWord, 4, 1, file);
            if (headerWord == 2) {
                needLightInit = 0;
            }
            tiles = (SavedTile300 *)Game_AllocateZeroed(g_mapHeight * g_mapWidth, sizeof(SavedTile300));
            if (!tiles) {
                g_errorFile = retail_source_path_001d42a0;
                g_errorLine = 723;
                Game_Error(3, mapAlloc300Message);
            }
            size_t count = (size_t)(g_mapHeight * g_mapWidth);
            if (fread(tiles, sizeof(SavedTile300), count, file) != count) {
                g_errorFile = retail_source_path_001d42cc;
                g_errorLine = 728;
                Game_Error(4, mapInvalidData300Format, path);
            }
            break;
        }
        default:
            g_errorFile = retail_source_path_001d430c;
            g_errorLine = 735;
            Game_Error(4, mapUnsupportedVersionFormat, path);
            break;
        }

        fclose(file);
    }

    Line_Initialize();
    PathSearch_Reset();

    if (g_customMapFlag) {
        for (int y = 0; y < g_mapHeight; ++y) {
            for (int x = 0; x < g_mapWidth; ++x) {
                MapElementView *cell = reinterpret_cast<MapElementView *>(
                    Line_MapElementAt(x, y, retail_source_path_001d4350, 753));
                unsigned short h = (unsigned short)(g_customMapHeightValue & 0x1fu);
                cell->heightWord = (unsigned short)((cell->heightWord & ~0x7c1fu) | h | (h << 10));
                unsigned short tw = (unsigned short)(cell->tileWord & 0x0fffu);
                tw = (unsigned short)((tw & ~0x000fu) | (g_customMapTerrainType & 0x0fu));
                tw = (unsigned short)((tw & ~0x0030u) | ((rand() & 0x3) << 4));
                tw = (unsigned short)((tw & ~0x01c0u) | ((rand() & 0x7) << 6));
                cell->tileWord = (unsigned short)(tw & 0xf1ffu);
                cell->heightWord |= 0x03e0u;
            }
        }
    } else {
        SavedTile300 *src = tiles;
        for (int y = 0; y < g_mapHeight; ++y) {
            for (int x = 0; x < g_mapWidth; ++x) {
                MapElementView *cell = reinterpret_cast<MapElementView *>(
                    Line_MapElementAt(x, y, retail_source_path_001d4370, 780));
                unsigned short h = (unsigned short)(src->height & 0x1fu);
                cell->heightWord = (unsigned short)((cell->heightWord & ~0x7c1fu) | h | (h << 10));
                cell->tileWord = (unsigned short)(src->word & 0x0fffu);
                memcpy(cell->payload, src->payload, sizeof(cell->payload));
                cell->heightWord |= 0x03e0u;
                ++src;
            }
        }
    }

    if (tiles) {
        Game_FreeSlot(&tiles);
        tiles = 0;
    }

    int x, y, i;

    for (y = 0; y < g_mapHeight; ++y) {
        for (x = 0; x < g_mapWidth; ++x) {
            MapElementView *cell = reinterpret_cast<MapElementView *>(
                Line_MapElementAt(x, y, retail_source_path_001d4390, 803));
            cell->tileWordCopy = cell->tileWord;
        }
    }

    for (y = 0; y < g_mapHeight; ++y) {
        unsigned char mask = 0xff;
        for (x = g_mapWidth - 1; x >= 0; --x) {
            mask <<= 1;
            MapElementView *cell = reinterpret_cast<MapElementView *>(
                Line_MapElementAt(x, y, retail_source_path_001d3e64, 101));
            if ((cell->heightWord & 0x03e0u) != 0x03e0u || (cell->tileWord & 0x000fu) == 0) {
                mask |= 1;
            }
            cell->coverage = mask;
        }
    }

    provisional_sub_caa0(g_mapWidth, g_mapHeight);
    provisional_sub_b9e0();

    if (needLightInit) {
        provisional_sub_bb70(0, 0, g_mapWidth, g_mapHeight, 0, 0, 0, 0);
    }

    int lfsr = 1;
    int count = 0;
    g_mapHvaCount = 20 * 20;
    do {
        if (lfsr < 20 * 20) {
            if (count >= 20 * 20) {
                Game_Assert(471, retail_source_path_001d4050, mapHvaAssertExpr);
            }
            g_mapHvaOrder[count++] = lfsr;
        }
        if (lfsr & 1) {
            lfsr ^= 0x480;
        }
        lfsr >>= 1;
    } while (lfsr != 1);
    g_mapHvaOrder[count] = 0;
    g_mapHvaState = 0;

    for (i = 0; i < 20 * 20; ++i) {
        g_mapIdLookup[i] = -1;
    }

    g_mapHvaActiveCount = Tile_GetHvaActiveCount();
    if (g_mapHvaActiveCount < 0) {
        g_mapHvaActiveCount = 0;
    }
    if (g_mapHvaActiveCount > 80) {
        g_mapHvaActiveCount = 80;
    }

    g_mapHvaRate = Tile_GetHvaRate();
    if (g_mapHvaRate < 1) {
        g_mapHvaRate = 1;
    }
    g_mapHvaEnabled = 1;

    for (i = 0; i < g_mapHvaActiveCount; ++i) {
        int slot = g_mapHvaOrder[g_mapHvaCursor++];
        g_mapHvaEntries[i].tileIndex = slot;
        g_mapHvaEntries[i].field4 = 0;
        g_mapHvaEntries[i].field5 = (unsigned char)(g_mapHvaRate + Random_NextClockSeeded(8));
        g_mapIdLookup[g_mapHvaEntries[i].tileIndex] = i;
        if (g_mapHvaCursor == 20 * 20) {
            g_mapHvaCursor = 0;
        }
    }

    memset(g_mapViewTileFlags, 0x80, sizeof(g_mapViewTileFlags));
    g_mapViewRedraw = 1;
    g_mapViewMode = 0;

    provisional_sub_1d290();

    char fogPath[256];
    Path_JoinParts(fogPath, g_graphicsPath, mapFogEmptyFirst, mapFogEmptySecond, mapFogFileName, mapFogEmptyExt);
    Fog_Init(3, fogPath, !g_mpShroudDisabled, !g_mpFogOfWarDisabled);

    g_customMapFlag = 0;
    return 1;
}

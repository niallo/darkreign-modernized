// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include <stdio.h>

struct MapChunkHeader {
    int kind;
    int id;
    long payloadSize;
};

extern "C" int __fastcall Map_FindChunk(FILE *file, int kind, int id) {
    fseek(file, 0, SEEK_SET);
    unsigned magic;
    fread(&magic, sizeof(magic), 1, file);
    if (magic != 0x5f50414d)
        return 0;

    int version, height, width;
    fread(&version, sizeof(version), 1, file);
    fread(&width, sizeof(width), 1, file);
    fread(&height, sizeof(height), 1, file);
    int tileSize;
    switch (version) {
    case 0x200:
        tileSize = 7;
        break;
    case 0x210:
        tileSize = 7;
        break;
    case 0x300: {
        int headerWord;
        fread(&headerWord, sizeof(headerWord), 1, file);
        tileSize = 6;
        break;
    }
    default:
        return 0;
    }

    fseek(file, tileSize * width * height, SEEK_CUR);
    int found = 0;
    MapChunkHeader chunk;
    while (!found) {
        if (!fread(&chunk, 1, sizeof(chunk), file))
            break;
        if (chunk.kind == kind && chunk.id == id)
            found = 1;
        else
            fseek(file, chunk.payloadSize, SEEK_CUR);
    }
    return found;
}


// Retain the exact writer immediately after its measured FindChunk neighbor.
// Writer declarations from retained candidate.
#include "file_io.h"
#include "game_error.h"
#include "map_element.h"
#include <errno.h>
#include <string.h>

extern "C" {
extern int g_mapWidth, g_mapHeight;
extern const char mapWriteMode[], mapOpenPath[], mapOpenFormat[];
extern const char mapAllocPath[], mapAllocMessage[], mapLookupPath[];
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
void __fastcall provisional_sub_b9e0();
}

#pragma pack(push, 1)
struct SavedTile {
    unsigned short word;
    unsigned char height;
    unsigned char payload[3];
};
#pragma pack(pop)

extern "C" int __fastcall Map_WriteTiles(const char *path) {
    FILE *file = Game_FOpen(path, mapWriteMode);
    if (!file) {
        g_errorFile = mapOpenPath;
        g_errorLine = 855;
        Game_Error(1, mapOpenFormat, path, errno);
    }
    int width = g_mapWidth, height = g_mapHeight;
    int magic = 0x5f50414d, version = 0x300, headerWord = 2;
    fwrite(&magic, 4, 1, file);
    fwrite(&version, 4, 1, file);
    fwrite(&width, 4, 1, file);
    fwrite(&height, 4, 1, file);
    fwrite(&headerWord, 4, 1, file);

    SavedTile *tiles = (SavedTile *)Game_Allocate(width * height * sizeof(SavedTile));
    if (!tiles) {
        g_errorFile = mapAllocPath;
        g_errorLine = 871;
        Game_Error(3, mapAllocMessage);
    }
    SavedTile *out = tiles;
    int x;
    for (int y = 0; y < height; ++y) {
        for (x = 0; x < width; ++x) {
            MapElement *cell = Line_MapElementAt(x, y, mapLookupPath, 879);
            out->height = (cell->words[6] >> 10) & 31;
            out->word = cell->words[2];
            memcpy(out->payload, &cell->words[4], sizeof(out->payload));
            ++out;
        }
    }
    fwrite(tiles, width * height * sizeof(SavedTile), 1, file);
    Game_FreeSlot(&tiles);
    fclose(file);
    provisional_sub_b9e0();
    return 1;
}

#include "map_element.h"

extern "C" {
extern int g_mapWidth, g_mapHeight;
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
extern const char retail_source_path_001d3f44[], retail_source_path_001d3f64[];
extern const char retail_source_path_001d3f84[], retail_source_path_001d3fa4[];
}

union TileWord {
    unsigned short value;
    struct {
        unsigned short corner : 4;
        unsigned short mode : 2;
        unsigned short first : 3;
        unsigned short second : 3;
    } bits;
};

union CornerCode {
    unsigned value;
    struct {
        unsigned topLeft : 4;
        unsigned topRight : 4;
        unsigned bottomRight : 4;
        unsigned bottomLeft : 4;
        unsigned mode : 2;
        unsigned first : 3;
        unsigned second : 3;
    } bits;
};

extern "C" CornerCode __fastcall provisional_sub_3cbf0(int x, int y) {
    CornerCode code;
    code.value = 0;
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight)
        return code;
    int right = x + 1 >= g_mapWidth ? x : x + 1;
    int bottom = y + 1 >= g_mapHeight ? y : y + 1;

    TileWord tile;
    tile.value = Line_MapElementAt(x, y, retail_source_path_001d3f44, 265)->words[2];
    code.bits.topLeft = tile.bits.corner;
    code.bits.mode = tile.bits.mode;
    code.bits.first = tile.bits.first;
    code.bits.second = tile.bits.second;
    tile.value = Line_MapElementAt(right, y, retail_source_path_001d3f64, 272)->words[2];
    code.bits.topRight = tile.bits.corner;
    tile.value = Line_MapElementAt(right, bottom, retail_source_path_001d3f84, 276)->words[2];
    code.bits.bottomRight = tile.bits.corner;
    tile.value = Line_MapElementAt(x, bottom, retail_source_path_001d3fa4, 280)->words[2];
    code.bits.bottomLeft = tile.bits.corner;
    return code;
}

// Compile the existing Map.c owner together with the recovered setter.

extern "C" {
extern const char retail_source_path_001d3e84[], retail_source_path_001d3ec4[];
}

static inline int coverageBit(const MapElement *tile) {
    return !(tile->words[2] & 15) || (tile->words[6] & 0x3e0) != 0x3e0;
}

struct CoverageTile {
    unsigned char prefix[11];
    unsigned char coverage;
    unsigned short lastWord;
};

static inline void updateCoverage(int x, int y, int value) {
    int left = x - 7;
    if (left < 0)
        left = 0;
    unsigned char mask = 1 << (x - left);
    unsigned char bits = value << (x - left);
    CoverageTile *tile = reinterpret_cast<CoverageTile *>(
        Line_MapElementAt(left, y, retail_source_path_001d3e84, 127));
    if (x < left)
        return;
    int count = x - left + 1;
    do {
        tile->coverage = (tile->coverage & ~mask) | bits;
        mask >>= 1;
        bits >>= 1;
        ++tile;
    } while (--count);
}

extern "C" void __fastcall Map_SetCorner(int x, int y, int corner) {
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight)
        return;
    MapElement *tile = Line_MapElementAt(x, y, retail_source_path_001d3ec4, 167);
    int previous = coverageBit(tile);
    reinterpret_cast<TileWord &>(tile->words[2]).bits.corner = corner;
    int current = coverageBit(tile);
    if (current != previous)
        updateCoverage(x, y, current);
}

extern "C" void __fastcall provisional_sub_3cb80(int x, int y, int value) { updateCoverage(x, y, value); }

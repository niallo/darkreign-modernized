#include "map_element.h"
#include "retail_strings.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern const char g_mapSetTileEffectSourcePath[];   // retail .data 0x1d3ea4: "D:\\Dev\\Projects\\DarkReign\\Map.c"
extern const char retail_source_path_001d3e84[];    // retail .data 0x1d3e84: "D:\\Dev\\Projects\\DarkReign\\Map.c"
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
}

namespace {

union TileEffectWord {
    unsigned short value;
    struct {
        unsigned short lowBits : 5;
        unsigned short effect : 5;
        unsigned short height : 5;
        unsigned short topBit : 1;
    } bits;
};

struct CoverageTile {
    unsigned char prefix[11];
    unsigned char coverage;
    unsigned short lastWord;
};

static inline int coverageBit(const MapElement *tile) {
    return !(tile->words[2] & 15) || (tile->words[6] & 0x3e0) != 0x3e0;
}

static inline void updateCoverage(int x, int y, int value) {
    int left = x - 7;
    if (left < 0)
        left = 0;
    unsigned char mask = 1 << (x - left);
    unsigned char bits = value << (x - left);
    CoverageTile *tile = reinterpret_cast<CoverageTile *>(
        Line_MapElementAt(left, y, DR_STR(retail_source_path_001d3e84, "D:\\Dev\\Projects\\DarkReign\\Map.c"), 127));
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

} // namespace

// Retail GOG 2.1.0.46 DKREIGN.EXE [0x3c450, 0x3c554) (Map.c).
extern "C" void __fastcall Map_SetTileEffect(int x, int y, int effect) {
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight)
        return;
    MapElement *tile = Line_MapElementAt(
        x, y, DR_STR(g_mapSetTileEffectSourcePath, "D:\\Dev\\Projects\\DarkReign\\Map.c"), 145);
    int previous = coverageBit(tile);
    reinterpret_cast<TileEffectWord &>(tile->words[6]).bits.effect = effect;
    int current = coverageBit(tile);
    if (current != previous)
        updateCoverage(x, y, current);
}

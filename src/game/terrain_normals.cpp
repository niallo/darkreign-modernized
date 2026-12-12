#include <stdlib.h>
#include <math.h>
#include "palette_intensity.h"

struct MapElement {
    unsigned short words[7];
};

struct TerrainVector {
    float x;
    float y;
    float z;
};

struct TerrainSample {
    TerrainVector normal[2];
    int lightDotBits[2];
    TerrainVector average;
    unsigned char averageIndex[2];
    unsigned short field2e;
    int interpolated[3][2];
};

struct TerrainLight {
    TerrainVector direction;
    unsigned char field0c[20];
};

// Declarations shared with the Terrain.c lighting caller at RVA 0xbf50.
extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern const char retail_source_path_001c5458[];
extern const char retail_source_path_001c4cb8[];
extern const char g_terrainSampleAllocCondition[];
extern const int g_terrainFaceOffsets[2][3][3];
extern const TerrainLight g_terrainLights[1];
extern unsigned char g_terrainIntensityClass[64];

void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);

int __fastcall provisional_sub_b1a0(int x, int y, float offsetX, float offsetY,
                                 const TerrainLight *light);

extern const TerrainVector g_terrainDefaultNormal = {0, 0, 1};
extern float g_terrainSlopeValues[63];
extern float g_terrainNormalScales[32][32];
extern const char retail_source_path_001c52a0[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c52c4[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c52e8[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c530c[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c5330[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c5354[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c5378[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c539c[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c53c0[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c53e4[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c5408[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
extern const char retail_source_path_001c542c[] = "D:\\Dev\\Projects\\DarkReign\\Terrain.c";
}

static inline int heightAt(int x, int y, const char *file, int line) {
    unsigned short word = Line_MapElementAt(x, y, file, line)->words[6];
    return (word & 0x7c00) >> 10;
}

// VC4.2 uses direction.y as the cursor and advances it by eight floats.
// The end address is only a sentinel. The caller consumes the stored float bits.
static inline void project(TerrainSample *sample, int face, const TerrainVector &normal,
                           const float *lightY) {
    const float *end = lightY + sizeof(TerrainLight) / sizeof(float);
    for (int index = 0; lightY < end; ++index) {
        float value = lightY[1] * normal.z;
        value += lightY[-1] * normal.x;
        value += lightY[0] * normal.y;
        lightY += sizeof(TerrainLight) / sizeof(float);
        reinterpret_cast<float *>(sample->lightDotBits)[2 * index + face] = value;
    }
}

extern "C" void __fastcall Terrain_ComputeFaceNormals(TerrainSample *sample, int x, int y) {
    if (x >= 0 && g_mapWidth > x && y >= 0 && g_mapHeight > y) {
        TerrainVector normal;
        float scale;
        int right = g_mapWidth - x == 1 ? g_mapWidth - 1 : x + 1;
        int bottom = g_mapHeight - y == 1 ? g_mapHeight - 1 : y + 1;
        if ((x + y) & 1) {
            int origin = heightAt(right, y, retail_source_path_001c52a0, 1199);
            int dx = heightAt(x, y, retail_source_path_001c52c4, 1200) - origin;
            int dy = heightAt(right, bottom, retail_source_path_001c52e8, 1201) - origin;
            {
                scale = g_terrainNormalScales[abs(dx)][abs(dy)];
                normal.x = (g_terrainSlopeValues[31 + dx] * scale);
                normal.y = -(g_terrainSlopeValues[31 + dy] * scale);
                normal.z = scale;
                sample->normal[1] = normal;
                project(sample, 1, normal, &g_terrainLights[0].direction.y);
            }
            origin = heightAt(x, bottom, retail_source_path_001c530c, 1226);
            dx = heightAt(right, bottom, retail_source_path_001c5330, 1227) - origin;
            dy = heightAt(x, y, retail_source_path_001c5354, 1228) - origin;
            {
                scale = g_terrainNormalScales[abs(dx)][abs(dy)];
                normal.x = -(g_terrainSlopeValues[31 + dx] * scale);
                normal.y = (g_terrainSlopeValues[31 + dy] * scale);
                normal.z = scale;
                sample->normal[0] = normal;
                project(sample, 0, normal, &g_terrainLights[0].direction.y);
            }
        } else {
            int origin = heightAt(x, y, retail_source_path_001c5378, 1262);
            int dx = heightAt(right, y, retail_source_path_001c539c, 1263) - origin;
            int dy = heightAt(x, bottom, retail_source_path_001c53c0, 1264) - origin;
            {
                scale = g_terrainNormalScales[abs(dx)][abs(dy)];
                normal.x = -(g_terrainSlopeValues[31 + dx] * scale);
                normal.y = -(g_terrainSlopeValues[31 + dy] * scale);
                normal.z = scale;
                sample->normal[0] = normal;
                project(sample, 0, normal, &g_terrainLights[0].direction.y);
            }
            origin = heightAt(right, bottom, retail_source_path_001c53e4, 1289);
            dx = heightAt(x, bottom, retail_source_path_001c5408, 1290) - origin;
            dy = heightAt(right, y, retail_source_path_001c542c, 1291) - origin;
            {
                scale = g_terrainNormalScales[abs(dx)][abs(dy)];
                normal.x = (g_terrainSlopeValues[31 + dx] * scale);
                normal.y = (g_terrainSlopeValues[31 + dy] * scale);
                normal.z = scale;
                sample->normal[1] = normal;
                project(sample, 1, normal, &g_terrainLights[0].direction.y);
            }
        }
    } else {
        sample->normal[0] = g_terrainDefaultNormal;
        sample->normal[1] = g_terrainDefaultNormal;
    }
}

#include <string.h>

extern "C" {
extern int provisional_levelCount;
extern unsigned char provisional_nodeHeight[0x1555];
extern const char heapSizeCondition[];
extern const char retail_source_path_001c4d10[];
extern const char retail_source_path_001c5124[];
}

static inline int belowMidpoint(int mid, int position) {
    return mid > position;
}

static inline void updateNodeHeights(int x, int y, int height) {
    int left, right, top, bottom;
    left = 0;
    top = 0;
    right = g_mapWidth;
    bottom = g_mapHeight;
    int node = 0;
    for (int level = 0; level < provisional_levelCount; ++level) {
        if (provisional_nodeHeight[node] < height)
            provisional_nodeHeight[node] = (unsigned char)height;
        int midY = (top + bottom) / 2;
        int child;
        if (y < midY) {
            child = 1;
            bottom = midY;
        } else {
            child = 3;
            top = midY;
        }
        int midX = (left + right) / 2;
        if (belowMidpoint(midX, x)) {
            right = midX;
        } else {
            ++child;
            left = midX;
        }
        node = 4 * node + child;
    }
}

extern "C" const char retail_source_path_001c5100[];

// VC4.2 lays these unsigned-short bit fields out from the low end of word 6.
// This typed view of MapElement storage relies on the recorded i386 profile.
struct TerrainHeights {
    unsigned short precedingWords[6];
    unsigned short surface : 5;
    unsigned short middle : 5;
    unsigned short base : 5;
    unsigned short flag : 1;
};

extern "C" void __fastcall Terrain_SetBaseHeight(int x, int y, int height) {
    while (x < 0) x += g_mapWidth;
    while (g_mapWidth <= x) x -= g_mapWidth;
    while (y < 0) y += g_mapHeight;
    while (g_mapHeight <= y) y -= g_mapHeight;

    MapElement *tile = Line_MapElementAt(x, y, retail_source_path_001c5100, 1073);
    TerrainHeights &h = reinterpret_cast<TerrainHeights &>(*tile);
    int old = h.base;
    int offset = h.surface - old;
    h.base = height;
    h.surface = height + offset;
    if (old < height)
        updateNodeHeights(x, y, height);
}

extern "C" void __fastcall provisional_sub_b9e0() {
    int low = 0;
    int limit = g_mapHeight < g_mapWidth ? g_mapHeight : g_mapWidth;
    unsigned heapsize = 1;
    unsigned width = 1;
    for (provisional_levelCount = 1; provisional_levelCount < 7; ++provisional_levelCount) {
        if (low + 1 >= limit) break;
        width *= 4;
        low = (low + limit) / 2;
        heapsize += width;
    }
    if (heapsize > sizeof(provisional_nodeHeight))
        Game_Assert(251, retail_source_path_001c4d10, heapSizeCondition);
    memset(provisional_nodeHeight, 0, heapsize);

    int x, y;
    for (y = 0; y < g_mapHeight; ++y) {
        for (x = 0; x < g_mapWidth; ++x) {
            int height = heightAt(x, y, retail_source_path_001c5124, 1101);
            updateNodeHeights(x, y, height);
        }
    }
}

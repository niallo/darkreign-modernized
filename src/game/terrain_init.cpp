#include <math.h>
#include <stdlib.h>
#include <string.h>

struct TerrainVector {
    float x;
    float y;
    float z;
};

struct TerrainLight {
    TerrainVector direction;
    float cosDiffuse;
    float invAmbient;
    float invSpecular;
};

extern "C" {
TerrainLight g_terrainLights[1] = {};
extern float g_terrainNormalScales[32][32];
extern float g_terrainSlopeValues[63];
extern unsigned char g_terrainIntensityClass[64];
extern int provisional_levelCount;
extern unsigned char provisional_nodeHeight[0x1555];
extern const int terrain_offsets_add0[8];
extern const char heapSizeCondition[];
extern const char retail_source_path_001c4d10[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

extern "C" void __fastcall provisional_sub_caa0(int width, int height) {
    int i, j;

    for (i = 0; i < 32; ++i) {
        for (j = 0; j < 32; ++j) {
            g_terrainNormalScales[i][j] =
                (float)(1.0 / sqrt((i * i + j * j) * 0.25f + 1.0f));
        }
    }

    float dx = (float)cos(15.0 * 3.141592654 / 180.0);
    float dy = (float)sin(15.0 * 3.141592654 / 180.0);
    float dz = (float)tan(-30.0 * 3.141592654 / 180.0);
    float invLen = 1.0f / (float)sqrt(dy * dy + dz * dz + dx * dx);
    dx *= invLen;
    dy *= invLen;
    dz *= invLen;
    g_terrainLights[0].direction.x = -dx;
    g_terrainLights[0].direction.y = -dy;
    g_terrainLights[0].direction.z = -dz;

    float c120 = (float)cos(120.0 * 3.141592654 / 180.0);
    float c20 = (float)cos(20.0 * 3.141592654 / 180.0);
    float c60 = (float)cos(60.0 * 3.141592654 / 180.0);
    if (c120 < -0.0001f) {
        g_terrainLights[0].invAmbient = -(1.0f / c120);
    } else {
        g_terrainLights[0].invAmbient = 0.0f;
    }
    if (c60 + 0.0001f < c20) {
        g_terrainLights[0].invSpecular = 1.0f / (c20 - c60);
    } else {
        g_terrainLights[0].invSpecular = 0.0f;
    }
    g_terrainLights[0].cosDiffuse = c60;

    int low = 0;
    int limit = height < width ? height : width;
    unsigned heapsize = 1;
    unsigned stride = 1;
    for (provisional_levelCount = 1; provisional_levelCount < 7; ++provisional_levelCount) {
        if (low + 1 >= limit) break;
        stride *= 4;
        low = (low + limit) / 2;
        heapsize += stride;
    }
    if (heapsize > sizeof(provisional_nodeHeight))
        Game_Assert(251, retail_source_path_001c4d10, heapSizeCondition);
    memset(provisional_nodeHeight, 0, heapsize);

    for (i = 0; i < 32; ++i) {
        g_terrainSlopeValues[31 + i] = i * 0.5f;
    }

    for (i = 0; i < 64; ++i) {
        int level = i * 256;
        int bestVal = terrain_offsets_add0[0];
        int bestIdx = 0;
        for (j = 1; j < 8; ++j) {
            if (abs(bestVal - level) > abs(terrain_offsets_add0[j] - level)) {
                bestVal = terrain_offsets_add0[j];
                bestIdx = j;
            }
        }
        g_terrainIntensityClass[i] = (unsigned char)bestIdx;
    }
}

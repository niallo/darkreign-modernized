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

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern const char retail_source_path_001c5458[];
extern const char retail_source_path_001c4cb8[];
extern const char g_terrainSampleAllocCondition[];
extern const int g_terrainFaceOffsets[2][3][3];
extern const TerrainLight g_terrainLights[1];
extern unsigned char g_terrainIntensityClass[64];
extern int g_paletteDivisionTable[0x2000];
extern const float g_terrainAverageScale8;
extern const float g_terrainAverageScale4;
extern const double g_terrainAverageQuantizeScale;
extern const double g_terrainAverageQuantizeBias;
extern const float g_terrainSubsampleStep;

void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);

void __fastcall Terrain_ComputeFaceNormals(TerrainSample *sample, int x, int y);
int __fastcall provisional_sub_b1a0(int x, int y, float offsetX, float offsetY,
                                   const TerrainLight *light);
}

static inline void addVector(TerrainVector &dst, const TerrainVector &src) {
    dst.x += src.x;
    dst.y += src.y;
    dst.z += src.z;
}

extern "C" void __fastcall provisional_sub_bf50(int x, int y, int width, int height) {
    int x0 = x > 0 ? x : 0;
    int y0 = y > 0 ? y : 0;
    int x1 = x + width;
    if (x1 >= g_mapWidth)
        x1 = g_mapWidth;
    int y1 = y + height;
    if (y1 >= g_mapHeight)
        y1 = g_mapHeight;

    int spanW = x1 - x0;
    int spanH = y1 - y0;
    if (spanW <= 0 || spanH <= 0)
        return;

    TerrainSample *norm[2];
    norm[0] = (TerrainSample *)Game_Allocate(2 * (spanW + 2) * sizeof(TerrainSample));
    if (!norm[0])
        Game_Assert(1402, retail_source_path_001c5458, g_terrainSampleAllocCondition);

    int rowToggle = 0;
    norm[1] = norm[0] + (spanW + 2);

    int gx;
    for (gx = x0 - 1; gx <= x1; ++gx) {
        Terrain_ComputeFaceNormals(&norm[1][gx - x0 + 1], gx, y0 - 1);
    }

    for (int gy = y0; gy <= y1; ++gy) {
        Terrain_ComputeFaceNormals(&norm[rowToggle][0], x0 - 1, gy);
        int prevToggle = 1 - rowToggle;

        for (gx = x0; gx <= x1; ++gx) {
            int idx = gx - x0;
            TerrainSample *curRight = &norm[rowToggle][idx + 1];
            Terrain_ComputeFaceNormals(curRight, gx, gy);

            TerrainSample *curLeft = &norm[rowToggle][idx];
            TerrainSample *prevRight = &norm[prevToggle][idx + 1];
            TerrainSample *prevLeft = &norm[prevToggle][idx];

            int parity = (gy + gx) & 1;
            curRight->average.z = 0.0f;
            curRight->average.y = 0.0f;
            curRight->average.x = 0.0f;

            if (parity) {
                addVector(curRight->average, prevLeft->normal[0]);
                addVector(curRight->average, prevLeft->normal[1]);
                addVector(curRight->average, prevRight->normal[0]);
                addVector(curRight->average, prevRight->normal[1]);
                addVector(curRight->average, curLeft->normal[0]);
                addVector(curRight->average, curLeft->normal[1]);
                addVector(curRight->average, curRight->normal[0]);
                addVector(curRight->average, curRight->normal[1]);
                curRight->average.x *= g_terrainAverageScale8;
                curRight->average.y *= g_terrainAverageScale8;
                curRight->average.z *= g_terrainAverageScale8;
            } else {
                addVector(curRight->average, prevLeft->normal[1]);
                addVector(curRight->average, prevRight->normal[0]);
                addVector(curRight->average, curLeft->normal[1]);
                addVector(curRight->average, curRight->normal[0]);
                curRight->average.x *= g_terrainAverageScale4;
                curRight->average.y *= g_terrainAverageScale4;
                curRight->average.z *= g_terrainAverageScale4;
            }

            int ix = (int)floor(curRight->average.x * g_terrainAverageQuantizeScale + g_terrainAverageQuantizeBias);
            int iy = (int)floor(curRight->average.y * g_terrainAverageQuantizeScale + g_terrainAverageQuantizeBias);
            if (ix < 0)
                ix = 0;
            if (ix >= 128)
                ix = 127;
            if (iy < 0)
                iy = 0;
            if (iy >= 128)
                iy = 127;
            curRight->averageIndex[0] = (unsigned char)ix;
            curRight->averageIndex[1] = (unsigned char)iy;

            if (gy > y0) {
                int vx = prevRight->averageIndex[0] << 5;
                int vy = prevRight->averageIndex[1] << 5;
                int dx = g_paletteDivisionTable[4096 + ((curRight->averageIndex[0] << 5) - vx)] << 3;
                int dy = g_paletteDivisionTable[4096 + ((curRight->averageIndex[1] << 5) - vy)] << 3;
                for (int k = 0; k < 3; ++k) {
                    prevRight->interpolated[k][0] = vx;
                    prevRight->interpolated[k][1] = vy;
                    vx += dx;
                    vy += dy;
                }
            }

            if (gx > x0 && gy > y0) {
                unsigned int packed = 0;
                for (int subY = 0; subY < 3; ++subY) {
                    int hx = prevLeft->interpolated[subY][0];
                    int hy = prevLeft->interpolated[subY][1];
                    int hdx = g_paletteDivisionTable[4096 + (prevRight->interpolated[subY][0] - hx)] << 3;
                    int hdy = g_paletteDivisionTable[4096 + (prevRight->interpolated[subY][1] - hy)] << 3;

                    for (int subX = 0; subX < 3; ++subX) {
                        if (subY == 1 && subX == 1) {
                            hx += hdx;
                            hy += hdy;
                            continue;
                        }

                        unsigned char intensity = g_paletteIntensity.values[((hy >> 5) << 8) + (hx >> 5)];
                        int shade = g_terrainIntensityClass[intensity];
                        hx += hdx;
                        hy += hdy;

                        int lightIndex = 0;
                        const TerrainLight *light = &g_terrainLights[0];
                        for (; light < &g_terrainLights[1]; ++light, ++lightIndex) {
                            int face = g_terrainFaceOffsets[parity][subY][subX];
                            int dotBits = prevLeft->lightDotBits[2 * lightIndex + face];
                            if (dotBits < 0x38d1b717 ||
                                provisional_sub_b1a0(gx - 1, gy - 1,
                                                    (float)subX * g_terrainSubsampleStep,
                                                    (float)subY * g_terrainSubsampleStep,
                                                    light) != 0) {
                                if (lightIndex == 0)
                                    shade = (shade >= 4) ? 2 : 1;
                                break;
                            }
                        }

                        packed = (packed << 3) + shade;
                    }
                }

                MapElement *tile = Line_MapElementAt(gx - 1, gy - 1, retail_source_path_001c4cb8, 29);
                unsigned char *dst = reinterpret_cast<unsigned char *>(tile) + 8;
                dst[0] = (unsigned char)(packed & 0xff);
                dst[1] = (unsigned char)((packed >> 8) & 0xff);
                dst[2] = (unsigned char)((packed >> 16) & 0xff);
            }
        }

        rowToggle = 1 - rowToggle;
    }

    Game_FreeSlot(&norm[0]);
}

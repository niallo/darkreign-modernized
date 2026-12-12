// Terrain.c, decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0xae40 (862 bytes).
// Previously bound as @provisional_sub_ae40@20.
// Computes the interpolated 3D surface position (x + offsetX, y + offsetY, z)
// on the triangulated terrain tile (x, y) using corner heights from Line_MapElementAt.
// Function name Terrain_CalcNormal is the lane-assigned semantic symbol; original
// Terrain.c function name and TU partition remain provisional.

#include "map_element.h"
#include "retail_strings.h"

struct TerrainVector {
    float x;
    float y;
    float z;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern float g_terrainSlopeValues[63];
extern const float terrainUnitWeight;

MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);

extern const char retail_source_path_001c4ec0[];
extern const char retail_source_path_001c4ee4[];
extern const char retail_source_path_001c4f08[];
extern const char retail_source_path_001c4f2c[];
extern const char retail_source_path_001c4f50[];
extern const char retail_source_path_001c4f74[];
extern const char retail_source_path_001c4f98[];
extern const char retail_source_path_001c4fbc[];
extern const char retail_source_path_001c4fe0[];
extern const char retail_source_path_001c5004[];
extern const char retail_source_path_001c5028[];
extern const char retail_source_path_001c504c[];
}

static inline float cornerHeight(int x, int y, const char *file, int line) {
    unsigned short word = Line_MapElementAt(x, y, file, line)->words[6];
    unsigned short index = (word & 0x7c00) >> 10;
    return g_terrainSlopeValues[31 + index];
}

extern "C" void __fastcall Terrain_CalcNormal(TerrainVector *out, int x, int y,
                                              float offsetX, float offsetY) {
    int right = g_mapWidth - x == 1 ? g_mapWidth - 1 : x + 1;
    int bottom = g_mapHeight - y == 1 ? g_mapHeight - 1 : y + 1;
    out->x = x + offsetX;
    out->y = y + offsetY;

    if ((x + y) & 1) {
        if (offsetY < offsetX) {
            float origin = cornerHeight(
                right, y,
                DR_STR(retail_source_path_001c4ec0, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                678);
            float dx = cornerHeight(
                x, y,
                DR_STR(retail_source_path_001c4ee4, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                679) - origin;
            float dy = cornerHeight(
                right, bottom,
                DR_STR(retail_source_path_001c4f08, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                680) - origin;
            out->z = (terrainUnitWeight - offsetX) * dx + offsetY * dy + origin;
        } else {
            float origin = cornerHeight(
                x, bottom,
                DR_STR(retail_source_path_001c4f2c, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                688);
            float dx = cornerHeight(
                right, bottom,
                DR_STR(retail_source_path_001c4f50, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                689) - origin;
            float dy = cornerHeight(
                x, y,
                DR_STR(retail_source_path_001c4f74, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                690) - origin;
            out->z = offsetX * dx + (terrainUnitWeight - offsetY) * dy + origin;
        }
    } else {
        if (terrainUnitWeight - offsetY > offsetX) {
            float origin = cornerHeight(
                x, y,
                DR_STR(retail_source_path_001c4f98, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                708);
            float dx = cornerHeight(
                right, y,
                DR_STR(retail_source_path_001c4fbc, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                709) - origin;
            float dy = cornerHeight(
                x, bottom,
                DR_STR(retail_source_path_001c4fe0, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                710) - origin;
            out->z = offsetX * dx + offsetY * dy + origin;
        } else {
            float origin = cornerHeight(
                right, bottom,
                DR_STR(retail_source_path_001c5004, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                718);
            float dx = cornerHeight(
                x, bottom,
                DR_STR(retail_source_path_001c5028, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                719) - origin;
            float dy = cornerHeight(
                right, y,
                DR_STR(retail_source_path_001c504c, "D:\\Dev\\Projects\\DarkReign\\Terrain.c"),
                720) - origin;
            out->z = (terrainUnitWeight - offsetX) * dx + (terrainUnitWeight - offsetY) * dy + origin;
        }
    }
}

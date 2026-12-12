#include <math.h>

struct TerrainVector {
    float x;
    float y;
    float z;
};

struct TerrainLight {
    TerrainVector direction;
    unsigned char field0c[20];
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int provisional_levelCount;
extern int *provisional_nodeHeight;
extern const TerrainLight g_terrainLights[1];
extern float g_terrainSlopeValues[63];

void __fastcall provisional_sub_bf50(int, int, int, int);
}

// Original function name is unknown. Output pointers are optional, as observed
// at RVA 0xee2c2 and the whole-map callers. No original aggregate layout claimed.
extern "C" void __fastcall provisional_sub_bb70(int x, int y, int width, int height,
    int *outX, int *outY, int *outWidth, int *outHeight) {
    int endY = y + height;
    int startX = x;
    int endX = x + width;
    int stopY = endY;
    int cellBottom = endY;
    int maximum = 0;
    if (x < 0) startX = 0;
    if (g_mapWidth < x + width) endX = g_mapWidth;
    int startY = y;
    if (y < 0) startY = 0;
    if (g_mapHeight < endY) stopY = g_mapHeight;
    for (int row = startY; row < stopY; row = cellBottom) {
        for (int column = startX; column < endX;) {
            int levels = provisional_levelCount - 1;
            int left = 0;
            int right = g_mapWidth;
            int top = 0;
            cellBottom = g_mapHeight;
            int node = 0;
            for (int level = 0; level < levels; ++level) {
                int middle = (top + cellBottom) / 2;
                int child;
                if (middle > row) {
                    child = 1;
                    cellBottom = middle;
                } else {
                    child = 3;
                    top = middle;
                }
                middle = (right + left) / 2;
                if (middle > column) right = middle;
                else { ++child; left = middle; }
                node = child + 4 * node;
            }
            int value = provisional_nodeHeight[node];
            if (maximum < value) maximum = value;
            column = right;
        }
    }

    TerrainVector corners[4];
    float z = g_terrainSlopeValues[31 + maximum];
    corners[0].x = (float)x;
    corners[0].y = (float)y;
    corners[0].z = z;
    corners[1].x = (float)(x + width);
    corners[1].y = (float)y;
    corners[1].z = z;
    corners[2].x = (float)x;
    corners[2].y = (float)endY;
    corners[2].z = z;
    corners[3].x = (float)(x + width);
    corners[3].y = (float)endY;
    corners[3].z = z;
    float minX = corners[0].x - 2.0f;
    float minY = corners[0].y - 2.0f;
    float maxX = corners[3].x + 2.0f;
    float maxY = corners[3].y + 2.0f;

    // The existing owner establishes direction and a 32-byte cursor stride.
    // End is a sentinel only; it does not claim separate 32-byte storage.
    const TerrainLight *light = g_terrainLights;
    const TerrainLight *end = light + 1;
    for (; light < end; ++light) {
        const TerrainVector &d = light->direction;
        if (d.z == 0.0f) {
            if (d.x < 0.0f) maxX = (float)g_mapWidth;
            else if (d.x > 0.0f) minX = 0.0f;
            if (d.y < 0.0f) maxY = (float)g_mapHeight;
            else if (d.y > 0.0f) minY = 0.0f;
        } else {
            float reciprocal = 1.0f / d.z;
            float dx = d.x * reciprocal;
            float dy = d.y * reciprocal;
            for (TerrainVector *corner = corners; corner < corners + 4; ++corner) {
                float distance = -corner->z;
                float px = distance * dx + corner->x;
                float py = distance * dy + corner->y;
                if (minX > px) minX = px;
                else if (maxX < px) maxX = px;
                if (minY > py) minY = py;
                else if (py > maxY) maxY = py;
            }
        }
    }
    if (minX < 0.0f) minX = 0.0f;
    if (g_mapWidth < maxX) maxX = (float)g_mapWidth;
    if (minY < 0.0f) minY = 0.0f;
    if (g_mapHeight < maxY) maxY = (float)g_mapHeight;
    int resultX = (int)floor(minX);
    int resultY = (int)floor(minY);
    int resultWidth = (int)(ceil(maxX) - floor(minX));
    int resultHeight = (int)(ceil(maxY) - floor(minY));
    if (outX) *outX = resultX;
    if (outY) *outY = resultY;
    if (outWidth) *outWidth = resultWidth;
    if (outHeight) *outHeight = resultHeight;
    provisional_sub_bf50(resultX, resultY, resultWidth, resultHeight);
}

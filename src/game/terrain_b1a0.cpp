#include <math.h>

struct MapElement {
    unsigned short words[7];
};

struct TerrainVector {
    float x;
    float y;
    float z;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern int provisional_levelCount;
extern unsigned char provisional_nodeHeight[0x1555];
extern float provisional_heightTable[32];

extern const char retail_source_path_001c5070[];
extern const char retail_source_path_001c5094[];
extern const char retail_source_path_001c50b8[];
extern const char retail_source_path_001c50dc[];

MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
void __fastcall Terrain_CalcNormal(TerrainVector *outPos, int x, int y, float offsetX, float offsetY);
int __fastcall Terrain_IntersectTilePlane(const TerrainVector *rayOrigin, const TerrainVector *rayDir,
                                    const TerrainVector *tileOrigin, const TerrainVector *planeNormal,
                                    const TerrainVector *planePoint, float *outU, float *outV);
}

static inline int heightAt(int x, int y, const char *file, int line) {
    unsigned short word = Line_MapElementAt(x, y, file, line)->words[6];
    return (word & 0x7c00) >> 10;
}

static inline int testTileIntersection(int x, int y, float curZ, const TerrainVector *origin,
                                       const TerrainVector *dir) {
    int rightX = (g_mapWidth - x == 1) ? (g_mapWidth - 1) : (x + 1);
    int bottomY = (g_mapHeight - y == 1) ? (g_mapHeight - 1) : (y + 1);
    TerrainVector v[4];
    v[0].z = provisional_heightTable[heightAt(x, y, retail_source_path_001c5070, 799)];
    v[1].z = provisional_heightTable[heightAt(rightX, y, retail_source_path_001c5094, 800)];
    v[2].z = provisional_heightTable[heightAt(x, bottomY, retail_source_path_001c50b8, 801)];
    v[3].z = provisional_heightTable[heightAt(rightX, bottomY, retail_source_path_001c50dc, 802)];

    if (curZ > 0.0f) {
        float maxZ = v[0].z;
        for (int i = 1; i < 4; ++i) {
            if (v[i].z > maxZ) {
                maxZ = v[i].z;
            }
        }
        if (curZ > maxZ) {
            return 0;
        }
    }

    float fx = (float)x;
    float fy = (float)y;
    v[0].x = fx;
    v[1].x = fx + 1.0f;
    v[2].x = fx;
    v[0].y = fy;
    v[1].y = fy;
    v[2].y = fy + 1.0f;
    v[3].y = fy + 1.0f;
    v[3].x = fx + 1.0f;

    TerrainVector normal;
    float u, vCoord;

    if ((x + y) & 1) {
        normal.x = v[0].z - v[1].z;
        normal.y = v[1].z - v[3].z;
        normal.z = 1.0f;
        if (Terrain_IntersectTilePlane(origin, dir, &v[0], &normal, &v[1], &u, &vCoord) && vCoord < u) {
            return 1;
        }
        normal.x = v[2].z - v[3].z;
        normal.y = v[0].z - v[2].z;
        normal.z = 1.0f;
        if (Terrain_IntersectTilePlane(origin, dir, &v[0], &normal, &v[2], &u, &vCoord) && vCoord >= u) {
            return 1;
        }
    } else {
        normal.x = v[0].z - v[1].z;
        normal.y = v[0].z - v[2].z;
        normal.z = 1.0f;
        if (Terrain_IntersectTilePlane(origin, dir, &v[0], &normal, &v[0], &u, &vCoord) && 1.0f - vCoord > u) {
            return 1;
        }
        normal.x = v[2].z - v[3].z;
        normal.y = v[1].z - v[3].z;
        normal.z = 1.0f;
        if (Terrain_IntersectTilePlane(origin, dir, &v[0], &normal, &v[3], &u, &vCoord) && 1.0f - vCoord <= u) {
            return 1;
        }
    }
    return 0;
}

extern "C" int __fastcall provisional_sub_b1a0(int x, int y, float offsetX, float offsetY,
                                               const TerrainVector *dir) {
    if (dir->z < 0.0f) {
        return 1;
    }

    float invDirX = (dir->x != 0.0f) ? (1.0f / dir->x) : 100000000.0f;
    float invDirY = (dir->y != 0.0f) ? (1.0f / dir->y) : 100000000.0f;

    TerrainVector origin;
    Terrain_CalcNormal(&origin, x, y, offsetX, offsetY);
    float curZ = origin.z;

    while (x >= 0 && g_mapWidth > x && y >= 0 && g_mapHeight > y) {
        int left = 0;
        int right = g_mapWidth;
        int top = 0;
        int bottom = g_mapHeight;
        int node = 0;
        int level = 0;

        for (;;) {
            if (provisional_heightTable[provisional_nodeHeight[node]] < curZ) {
                if (level == 0) {
                    return 0;
                }
                float tx = ((dir->x < 0.0f ? (float)left : (float)right) - origin.x) * invDirX;
                float ty = ((dir->y < 0.0f ? (float)top : (float)bottom) - origin.y) * invDirY;
                float t = (ty <= tx) ? ty : tx;
                curZ = origin.z + t * dir->z;
                t += 0.0001f;
                x = (int)floor(origin.x + t * dir->x);
                y = (int)floor(origin.y + t * dir->y);
                break;
            }

            if (provisional_levelCount - level == 1) {
                while (x >= left && right > x && y >= top && bottom > y) {
                    if (testTileIntersection(x, y, curZ, &origin, dir)) {
                        return 1;
                    }
                    float tx;
                    if (dir->x < 0.0f) {
                        tx = ((float)x - origin.x) * invDirX;
                    } else {
                        tx = ((float)x - origin.x + 1.0f) * invDirX;
                    }
                    float ty;
                    if (dir->y < 0.0f) {
                        ty = ((float)y - origin.y) * invDirY;
                    } else {
                        ty = ((float)y - origin.y + 1.0f) * invDirY;
                    }
                    float t = (ty <= tx) ? ty : tx;
                    curZ = origin.z + t * dir->z;
                    t += 0.0001f;
                    x = (int)floor(origin.x + t * dir->x);
                    y = (int)floor(origin.y + t * dir->y);
                }
                break;
            }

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
            if (x < midX) {
                right = midX;
            } else {
                ++child;
                left = midX;
            }

            ++level;
            node = 4 * node + child;
        }
    }

    return 0;
}

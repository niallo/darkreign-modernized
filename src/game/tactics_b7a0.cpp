// Terrain.c, decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0xb7a0 (237 bytes).
// Previously bound as @provisional_sub_b7a0@28.
// Intersects a ray (rayOrigin, rayDir) with a tile triangle plane defined by
// (planePoint, planeNormal) where planeNormal->z is implicitly 1.0f, returning 1
// and writing tile-local coordinates (*outU, *outV) in [0.0f, 1.0f) when t >= 0.0001f.
// Function name Terrain_IntersectTilePlane is the lane-assigned semantic symbol;
// original Terrain.c function name and TU partition remain provisional.

struct TerrainVector {
    float x;
    float y;
    float z;
};

extern "C" int __fastcall Terrain_IntersectTilePlane(
    const TerrainVector *rayOrigin,
    const TerrainVector *rayDir,
    const TerrainVector *tileOrigin,
    const TerrainVector *planeNormal,
    const TerrainVector *planePoint,
    float *outU,
    float *outV) {
    float denom = rayDir->x * planeNormal->x + rayDir->y * planeNormal->y + rayDir->z;
    if (denom != 0.0f) {
        float t = ((planePoint->x * planeNormal->x + planePoint->y * planeNormal->y + planePoint->z) -
                   (rayOrigin->x * planeNormal->x + rayOrigin->y * planeNormal->y + rayOrigin->z)) /
                  denom;
        if (t < 0.0001f) {
            return 0;
        }

        *outU = rayDir->x * t - tileOrigin->x + rayOrigin->x;
        if (*outU < 0.0f || *outU >= 1.0f) {
            return 0;
        }

        *outV = rayDir->y * t - tileOrigin->y + rayOrigin->y;
        if (*outV < 0.0f || *outV >= 1.0f) {
            return 0;
        }

        return 1;
    }

    return 0;
}

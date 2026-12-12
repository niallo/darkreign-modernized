// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x3e9c0, 0x3e9ee) (46 bytes).
// Provisional inventory label: sub_3e9c0 (Map.c helper called from the map editor
// new-map dialog at RVA 0x0f67a4).
// Stores custom map generation parameters in the Map.c globals consumed by
// Map_LoadOrCreate (src/map_3d090.cpp) and sets g_customMapFlag = 1.

extern "C" {
extern int g_customMapFlag;        // RVA 0x2195d0
extern int g_customMapWidth;       // RVA 0x2195d4
extern int g_customMapHeight;      // RVA 0x2195d8
extern int g_customMapHeightValue; // RVA 0x2195dc
extern int g_customMapTerrainType; // RVA 0x2195e0
}

extern "C" void __fastcall Map_SetCustomParameters(
    int width,
    int height,
    int heightValue,
    int terrainType)
{
    g_customMapWidth = width;
    g_customMapHeight = height;
    g_customMapHeightValue = heightValue;
    g_customMapTerrainType = terrainType;
    g_customMapFlag = 1;
}

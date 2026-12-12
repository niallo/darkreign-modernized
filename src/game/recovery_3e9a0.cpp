extern "C" {
extern int g_customMapFlag;
extern int g_customMapWidth;
extern int g_customMapHeight;
extern int g_customMapHeightValue;
extern int g_customMapTerrainType;

void __fastcall CustomMap_ClearState() {
    g_customMapFlag = 0;
    g_customMapWidth = 0;
    g_customMapHeight = 0;
    g_customMapHeightValue = 0;
    g_customMapTerrainType = 0;
}
}

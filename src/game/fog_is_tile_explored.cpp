// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1cfc0, 0x1d013) (83 bytes)
// Queue/binding symbol: @Fog_IsTileExplored@12
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0xa414a, 0xa4183, 0xafd69, 0xc5e1a, 0xca29b call 0x1cfc0 with
//   ecx = x, edx = y, [esp+4] = team, testing eax != 0.

extern "C" {
extern unsigned char g_bypassTileVisibility;            // RVA 0x1c9eac
extern int g_mapWidth;                                  // RVA 0x1e5a7c
extern int g_mapHeight;                                 // RVA 0x1e5a80
extern unsigned short **g_teamVisibleTiles[9];          // RVA 0x3425c0
}

extern "C" int __fastcall Fog_IsTileExplored(int x, int y, int team) {
    if (g_bypassTileVisibility)
        return 1;
    if (x < 0 || x >= g_mapWidth || y < 0 || y >= g_mapHeight)
        return 0;
    return g_teamVisibleTiles[team][y][x] & 0x8000;
}

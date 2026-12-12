#include <string.h>

// GOG DKREIGN.EXE RVA 0x3cf70, formerly provisional_sub_3cf70.
// Layout agrees with the HVA update and tile-render consumers. Shared-header
// promotion is left to integration because this lane owns only this source.
struct MapHvaEntry {
    int slot;
    unsigned char frame;
    unsigned char timer;
    unsigned char reserved[2];
};
extern "C" {
extern int g_mapHvaCursor;
extern int g_mapHvaActiveCount;
extern int g_mapHvaRate;
extern int g_mapHvaEnabled;
MapHvaEntry g_mapHvaEntries[80] = {};
extern int g_mapHvaOrder[400];
extern int g_mapIdLookup[400];
// Existing canonical bindings; do not introduce duplicate-RVA aliases.
int __fastcall Tile_GetHvaRate();
int __fastcall Tile_GetHvaActiveCount();
unsigned __fastcall Random_NextClockSeeded(unsigned limit);
}

extern "C" void __fastcall Map_InitializeHvaAnimation()
{
    memset(g_mapIdLookup, -1, sizeof(g_mapIdLookup));
    g_mapHvaActiveCount = Tile_GetHvaActiveCount();
    g_mapHvaActiveCount = g_mapHvaActiveCount > 0 ? g_mapHvaActiveCount : 0;
    g_mapHvaActiveCount = g_mapHvaActiveCount < 80 ? g_mapHvaActiveCount : 80;
    g_mapHvaRate = Tile_GetHvaRate();
    g_mapHvaRate = g_mapHvaRate > 1 ? g_mapHvaRate : 1;
    g_mapHvaEnabled = 1;
    for (int index = 0; index < g_mapHvaActiveCount; ++index) {
        g_mapHvaEntries[index].slot = g_mapHvaOrder[g_mapHvaCursor++];
        g_mapHvaEntries[index].frame = 0;
        g_mapHvaEntries[index].timer = (unsigned char)(Random_NextClockSeeded(8) + g_mapHvaRate);
        g_mapIdLookup[g_mapHvaEntries[index].slot] = index;
        if (g_mapHvaCursor == 400)
            g_mapHvaCursor = 0;
    }
}

// LP64 override for src/aibuild_check_site_level_and_clearance.cpp (RVA 0x4cef0).
// Aligns BuildType::width/height (+612) with canonical LP64 BuildingType.
#include "map_element.h"
#include "retail_strings.h"

struct BuildType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[612];
#else
    unsigned char unknown00[0x224];
#endif
    unsigned int unknownBits : 16;
    signed int width : 4;
    signed int height : 4;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern const char retail_source_path_001d82ec[];
extern const char retail_source_path_001d8310[];
extern const char retail_source_path_001d8334[];
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
}

static inline int __fastcall Aibuild_IsAreaPassable(int x, int y, int width, int height)
{
    if (x < 0 || x + width > g_mapWidth || y < 0 || y + height > g_mapHeight)
        return 0;

    for (int dy = 0; dy < height; ++dy) {
        for (int dx = 0; dx < width; ++dx) {
            MapElement *cell = Line_MapElementAt(
                x + dx, y + dy,
                DR_STR(retail_source_path_001d82ec, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                3161);
            if ((cell->words[6] & 0x3e0) != 0x3e0)
                return 0;
        }
    }
    return 1;
}

static inline int __fastcall Aibuild_IsAreaLevel(int x, int y, int width, int height)
{
    if (x < 0 || x + width > g_mapWidth || y < 0 || y + height > g_mapHeight)
        return 0;

    int baseHeight = Line_MapElementAt(
        x, y,
        DR_STR(retail_source_path_001d8310, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
        3185)->words[6] & 0x1f;

    for (int dy = 0; dy < height; ++dy) {
        for (int dx = 0; dx < width; ++dx) {
            int tileHeight = Line_MapElementAt(
                x + dx, y + dy,
                DR_STR(retail_source_path_001d8334, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                3190)->words[6] & 0x1f;
            if (tileHeight != baseHeight)
                return 0;
        }
    }
    return 1;
}

extern "C" int __fastcall Aibuild_CheckSiteLevelAndClearance(
    int teamId, BuildType *bt, int x, int y)
{
    (void)teamId;
    if (!Aibuild_IsAreaLevel(x, y + bt->height - 1, bt->width, 3))
        return 0;
    return Aibuild_IsAreaPassable(x - 2, y - 2, bt->width + 4, bt->height + 4) != 0;
}

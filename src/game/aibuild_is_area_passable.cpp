// Reconstruction of Aibuild_IsAreaPassable (provisional_sub_4cd60)
// Retail target: GOG 2.1.0.46 DKREIGN.EXE (decoded build/game.pe)
// RVA [0x4cd60, 0x4ce10) (176 bytes), profile vc42-squad.
// Source clues: D:\Dev\Projects\DarkReign\Aibuild.c (line 3161 / 0xc59).

#include "map_element.h"
#include "retail_strings.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern const char retail_source_path_001d82ec[];
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
}

extern "C" int __fastcall Aibuild_IsAreaPassable(int x, int y, int width, int height)
{
    if (x < 0 || width + x > g_mapWidth || y < 0 || y + height > g_mapHeight)
        return 0;

    for (int dy = 0; dy < height; ++dy) {
        for (int dx = 0; dx < width; ++dx) {
            MapElement *cell = Line_MapElementAt(
                dx + x, y + dy,
                DR_STR(retail_source_path_001d82ec, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                3161);
            if ((cell->words[6] & 0x3e0) != 0x3e0)
                return 0;
        }
    }
    return 1;
}

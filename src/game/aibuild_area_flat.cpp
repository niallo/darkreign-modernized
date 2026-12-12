#include "map_element.h"
#include "retail_strings.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
extern const char retail_source_path_001d8310[];
extern const char retail_source_path_001d8334[];
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
}

/*
 * GOG 2.1.0.46 DKREIGN.EXE RVA 0x4ce10 (218 B), queue provisional_sub_4ce10.
 * Source file clues: D:\Dev\Projects\DarkReign\Aibuild.c lines 3185 (0xc71) and 3190 (0xc76).
 * Checks whether the rectangular map footprint [x, x + width) x [y, y + height)
 * lies within map bounds and has uniform terrain elevation (words[6] & 0x1f).
 */
extern "C" int __fastcall Aibuild_IsAreaFlat(int x, int y, int width, int height) {
    int baseElevation;
    int dy;
    int dx;

    if (x < 0 || width + x > g_mapWidth || y < 0 || y + height > g_mapHeight) {
        return 0;
    }

    baseElevation = Line_MapElementAt(
                        x,
                        y,
                        DR_STR(retail_source_path_001d8310, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                        3185)
                        ->words[6] &
                    0x1f;

    for (dy = 0; dy < height; ++dy) {
        for (dx = 0; dx < width; ++dx) {
            if (baseElevation != (Line_MapElementAt(
                                      dx + x,
                                      y + dy,
                                      DR_STR(retail_source_path_001d8334, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"),
                                      3190)
                                      ->words[6] &
                                  0x1f)) {
                return 0;
            }
        }
    }

    return 1;
}

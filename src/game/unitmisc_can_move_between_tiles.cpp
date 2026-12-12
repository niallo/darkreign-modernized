#include <stdlib.h>
#include "unit.h"
#include "unit_type.h"
#include "map_element.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall UnitType_GetTilePassability(UnitType *type, int x, int y,
                                           int *speed, int *maxSlope);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
extern const char g_unitmiscAssertU[];
extern const char retail_source_path_001e61e0[];
extern const char retail_source_path_001e6208[];
extern const char retail_source_path_001e6230[];
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x6d2d0, 0x6d396) (198 bytes).
// Queue symbol: provisional_sub_6d2d0; source path clues point to Unitmisc.c.
// Checks whether unit `u` can traverse between tiles (x1, y1) and (x2, y2)
// based on tile passability (speed != 0) and elevation delta <= maxSlope for both tiles.
extern "C" int __fastcall UnitMisc_CanMoveBetweenTiles(
    SquadMember *u, int x1, int y1, int x2, int y2) {
    int speed1;
    int maxSlope1;
    int speed2;
    int maxSlope2;

    if (!u) {
        DR_ASSERT_FILE_AT(548,
                          retail_source_path_001e61e0,
                          "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c",
                          g_unitmiscAssertU,
                          "u");
    }

    UnitType_GetTilePassability(u->type, x1, y1, &speed1, &maxSlope1);
    UnitType_GetTilePassability(u->type, x2, y2, &speed2, &maxSlope2);

    int h1 = Line_MapElementAt(x1, y1,
                               DR_STR(retail_source_path_001e6208,
                                      "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c"),
                               554)->words[6] & 31;
    int h2 = Line_MapElementAt(x2, y2,
                               DR_STR(retail_source_path_001e6230,
                                      "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c"),
                               554)->words[6] & 31;

    int dh = abs(h1 - h2);
    if (dh > maxSlope1 || !speed1 || maxSlope2 < dh || !speed2) {
        return 0;
    }
    return 1;
}

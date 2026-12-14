#include "battle_camera.h"
// LP64 override for src/igidisp_is_unit_in_view.cpp (@Igidisp_IsUnitInView@4).
#include "retail_strings.h"
#include "unit.h"

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern "C" char retail_source_path_001d0a9c[];
extern "C" char igidisp_assertUnit_1d0a98[];
extern "C" int g_mapViewTileX;
extern "C" int g_mapViewTileY;

extern "C" int __fastcall Igidisp_IsUnitInView(const SquadMember *unit)
{
    if (!unit) {
        DR_ASSERT_FILE_AT(
            590,
            retail_source_path_001d0a9c,
            "D:\\Dev\\Projects\\DarkReign\\Igidisp.c",
            igidisp_assertUnit_1d0a98,
            "u");
    }

    int tileX = unit->x;
    int tileY = unit->y;
    int prevTileX = *reinterpret_cast<const int *>(unit->unknown1c8 + 8);
    int prevTileY = *reinterpret_cast<const int *>(unit->unknown1c8 + 12);

    if ((tileX >= g_mapViewTileX && tileX <= g_mapViewTileX + BattleTilesX() &&
         tileY >= g_mapViewTileY && tileY <= g_mapViewTileY + BattleTiles()) ||
        (prevTileX >= g_mapViewTileX && prevTileX <= g_mapViewTileX + BattleTilesX() &&
         prevTileY >= g_mapViewTileY && prevTileY <= g_mapViewTileY + BattleTiles())) {
        return 1;
    }
    return 0;
}

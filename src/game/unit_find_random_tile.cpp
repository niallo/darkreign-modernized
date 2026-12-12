#include "team_data.h"
#include "unit_type.h"

struct EffectType {
    unsigned char unknown00[0x164];
    int index;
};

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;

unsigned __fastcall Random_NextLevelSeeded(unsigned limit);
void *__fastcall Unit_AtTile(int moveLevel, int x, int y);
int __fastcall RegionGrid_HasRegion(int effect, int x, int y);
void *__fastcall provisional_Unitinit_c_routine_at_0x730c0(UnitType *type, int team, int id, int x, int y);

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x55190..0x55291 (size 257 bytes).
// Queue provisional symbol: @provisional_sub_55190@8.
// Attempts up to 100 times to spawn a unit of `unitType` for `team` on a
// random unoccupied, passable tile within +/-5 tiles of the team's starting
// position (g_teamData[team].value24C / 24, g_teamData[team].value250 / 24).
void __fastcall Unit_SpawnAtRandomTile(int team, UnitType *unitType) {
    int placed = 0;
    int attempts = 0;
    int effectIndex = unitType->effects->index;

    do {
        if (attempts >= 100) {
            break;
        }
        int tileY = -1;
        int tileX = -1;
        while (tileX <= 0 || tileX >= g_mapWidth) {
            tileX = g_teamData[team].value24C / 24 + (int)Random_NextLevelSeeded(10) - 5;
        }
        while (tileY <= 0 || tileY >= g_mapHeight) {
            tileY = g_teamData[team].value250 / 24 + (int)Random_NextLevelSeeded(10) - 5;
        }
        if (Unit_AtTile(unitType->moveLevel, tileX, tileY) == 0 &&
            RegionGrid_HasRegion(effectIndex, tileX, tileY) != 0 &&
            provisional_Unitinit_c_routine_at_0x730c0(unitType, team, -1, tileX, tileY) != 0) {
            placed = 1;
        }
        attempts++;
    } while (!placed);
}
}

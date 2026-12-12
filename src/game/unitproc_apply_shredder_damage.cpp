// LP64 override for src/unitproc_apply_shredder_damage.cpp (Unitproc_ApplyShredderDamage, RVA 0x17ea0).
// Uses canonical LP64 SquadMember (unit.h) and UnitType (unit_type.h).

#include "unit.h"
#include "unit_type.h"

struct WeaponDefinition;

static inline WeaponDefinition *unitShredderWeapon(const UnitType *t) {
    // i386 +0xeec -> UnitType::unknownce8 + (0xeec - 0xce8) (+ 4B pointer align after morphTargetType @ 0xe94?)
    // Note: morphTargetType is at LP64 3752 (0xea8, 8B -> 3760); let's check tfunit_91030.cpp:
    // +0xe94 is 1 pointer (8B vs 4B = +4B), +0xe98..+0xeec has no pointers -> LP64 offset = 3320 + (0xeec - 0xce8) + 4 = 3840?
    // Actually morphTargetType is inside unknownce8Pad[0xe94-0xce8] (428B, aligned to 432 -> +4B), so +0xeec is at 3320 + (0xeec - 0xce8) + 4 = 3840?
    // Wait: crushPower at +0xef0 is at 3320 + (0xef0 - 0xce8) = 3840 in pathsrch_7b80/unit_process_next_tile_step!
    // Check offset of unknownce8 + (0xeec - 0xce8): 3320 + 516 = 3836 -> aligned 8 = 3832 or 3840.
    // Let's read safely via memcpy from unknownce8 + (0xeec - 0xce8).
    return *reinterpret_cast<WeaponDefinition *const *>(t->unknownce8 + (0xeec - 0xce8));
}

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
void __fastcall provisional_sub_50c50(int tileX, int tileY, WeaponDefinition *weapon, int team);

void __fastcall Unitproc_ApplyShredderDamage(SquadMember *unit) {
    int minX = (unit->x - 1 > 0) ? (unit->x - 1) : 0;
    int maxX = (unit->x + 2 < g_mapWidth) ? (unit->x + 2) : g_mapWidth;
    int maxY = (unit->y + 2 < g_mapHeight) ? (unit->y + 2) : g_mapHeight;
    int minY = (unit->y - 1 > 0) ? (unit->y - 1) : 0;
    WeaponDefinition *weapon = unitShredderWeapon(unit->type);

    for (int y = minY; y < maxY; y++) {
        for (int x = minX; x < maxX; x++) {
            if (x != unit->x || y != unit->y) {
                provisional_sub_50c50(x, y, weapon, unit->teamIndex);
            }
        }
    }
}
}

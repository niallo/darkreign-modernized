#include "dr_types.h"
// GOG 2.1.0.46, RVA 0x50670. Names are provisional.
#include "game_error.h"
struct AnimType;
struct ExplosionType;
struct SoundResource;
struct WeaponSoundSlot {
    int index, volume, state;
    SoundResource *resource;
};

// Field names shared with the retained Tfweapon.c parser where supported.
struct WeaponRecord {
    char name[64];
    int movement;
    float range;
    int field48, field4c, attribute50, firingInterval, attribute58;
    int directDamage, directDamageRadius;
    float speed, speed68, speed6c;
    int speed70;
    unsigned char field74;
    int energyWeapon;
    AnimType *animation;
    int smokeExplosionInterval;
    ExplosionType *smokeExplosion, *hitExplosion, *fireExplosion;
    int offense, damage, field98;
    unsigned char smartCollateral, canShootFlyers, canShootGround, canShootGroundUnits;
    unsigned char canShootBuildings, canShootIndirect, canOnlyShootHumans, canOnlyShootNonHumans;
    unsigned char canCancelBoosting, unknownA5[3], fieldA8;
    int fieldAC, fieldB0, fieldB4, fieldB8, fieldBC, fieldC0, fieldC4, fieldC8;
    unsigned char fieldCC, fieldCD, unknownCE[2], hasSelfDestruct;
    int fieldD4, fieldD8, fieldDC, fieldE0;
    WeaponSoundSlot fireSound, hitSound;
};

DR_I386_SIZE_CHECK(CheckWeaponRecordSize, sizeof(WeaponRecord) == 0x104);


extern "C" {
extern int weaponCount;
extern WeaponRecord *weaponRecords[];
extern const char weaponFile280[], weaponLimitFormat[];
void *Game_Allocate(unsigned size);
void weapon_reset_504f0(WeaponRecord *);

WeaponRecord *weapon_allocate_50670() {
    if (weaponCount >= 128) {
        g_errorFile = weaponFile280;
        g_errorLine = 280;
        Game_Error(4, weaponLimitFormat, 128);
    }
    WeaponRecord *weapon = (WeaponRecord *)Game_Allocate(sizeof(WeaponRecord));
    weapon_reset_504f0(weapon);
    weaponRecords[weaponCount++] = weapon;
    return weapon;
}
}

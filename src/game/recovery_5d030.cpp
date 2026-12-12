#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x5d030, 0x5d0ff) (207 bytes).
// Queue symbol: provisional_sub_5d030 -> semantic name: Tfweapon_ParseSetHitSound.
// Parses a Tfweapon.c SetHitSound(<filename> <volume>) statement and creates
// the weapon's hit SoundEffect (defaulting negative volumes to 80).

#include "retail_strings.h"
#include "tfparse.h"

struct AnimType;
struct ExplosionType;
struct SoundResource;

struct WeaponSoundSlot {
    int index, volume, state;
    SoundResource *resource;
};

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
extern const char text_1df9e0[];  // RVA 0x1df9e0: "SetHitSound"
extern const char text_1df9ec[];  // RVA 0x1df9ec: ""
extern const char text_1df9f0[];  // RVA 0x1df9f0: "_Volume_"

unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int tokenKind, const char *keyword);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *buffer, int capacity);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
void __fastcall Sound_CreateEffect(WeaponSoundSlot *slot, const char *filename, int volume);

unsigned __fastcall Tfweapon_ParseSetHitSound(TextReader *reader, int tokenKind, WeaponRecord *weapon)
{
    int volume;
    char filename[64];
    char volumeToken[64];

    if (!Tfparse_ExpectKeyword(reader, tokenKind, DR_STR(text_1df9e0, "SetHitSound"))) {
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, filename, 64)) {
        Tfparse_ReportExpected(reader, DR_STR(text_1df9ec, ""), filename);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, volumeToken, &volume)) {
        Tfparse_ReportExpected(reader, DR_STR(text_1df9f0, "_Volume_"), volumeToken);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    Sound_CreateEffect(&weapon->hitSound, filename, volume < 0 ? 80 : volume);
    return 1;
}
}

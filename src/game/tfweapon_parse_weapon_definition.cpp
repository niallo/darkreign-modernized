#include "dr_types.h"
// Behavioral reconstruction of GOG 2.1.0.46 Tfweapon.c parser at RVA 0x5d520.
// Target profile: vc42-squad (VC 4.2 CL.EXE 10.20.6166, /nologo /c /Gy /MD /Gr /G5 /O2 /Oy-).
#include <stddef.h>
#include <string.h>

#include "anim.h"
#include "game_report.h"
#include "text_reader.h"
#include "tfparse.h"

struct ExplosionType;
struct SoundResource;

struct WeaponSoundSlot {
    int index;
    int volume;
    int state;
    SoundResource *resource;
};

struct WeaponRecord {
    char name[64];
    int movement;
    unsigned attribute44;
    unsigned char unknown48[8];
    int attribute50;
    int firingInterval;
    int attribute58;
    int directDamage;
    int directDamageRadius;
    unsigned speed64;
    unsigned speed68;
    unsigned speed6c;
    int speed70;
    unsigned char unknown74[4];
    int energyWeapon;
    AnimType *animation;
    int smokeExplosionInterval;
    ExplosionType *smokeExplosion;
    ExplosionType *hitExplosion;
    ExplosionType *fireExplosion;
    int offense;
    unsigned char unknown94[8];
    unsigned char smartCollateral;
    unsigned char canShootFlyers;
    unsigned char canShootGround;
    unsigned char canShootGroundUnits;
    unsigned char canShootBuildings;
    unsigned char canShootIndirect;
    unsigned char canOnlyShootHumans;
    unsigned char canOnlyShootNonHumans;
    unsigned char canCancelBoosting;
    unsigned char unknownA5[0x2b];
    unsigned char hasSelfDestruct;
    unsigned char unknownD1[0x13];
    WeaponSoundSlot fireSound;
    WeaponSoundSlot hitSound;
};

DR_I386_SIZE_CHECK(WeaponRecordSizeCheck, sizeof(WeaponRecord) == 0x104);
DR_I386_SIZE_CHECK(TextReaderLineCheck, offsetof(TextReader, line) == 0x110);

extern "C" {
// Claimed / bound callees
unsigned __fastcall Tfparse_ReadToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *, int, const char *);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *);
void __fastcall provisional_Tfparse_04a2b0(TextReader *);
AnimType *__fastcall AnimType_Find(const char *);
ExplosionType *__fastcall ExplosionType_Find(const char *);
char *__fastcall String_CopyBounded(char *, const char *, unsigned);
void __fastcall weapon_reset_504f0(WeaponRecord *);
WeaponRecord *__fastcall weapon_allocate_50670();
void __fastcall Sound_CreateEffect(WeaponSoundSlot *, const char *, int);
unsigned __fastcall tfweapon_movement_5c210(TextReader *, int, WeaponRecord *);

// Unbound Tfweapon.c / Weapon.c callees (binding proposals recorded for parent adoption)
WeaponRecord *__fastcall WeaponType_Find(const char *);
unsigned __fastcall Tfweapon_ParseBooster(TextReader *, int, WeaponRecord *);
unsigned __fastcall Tfweapon_ParseSpeed(TextReader *, int, WeaponRecord *);
unsigned __fastcall Tfweapon_ParseSetAttributes(TextReader *, int, WeaponRecord *);
unsigned __fastcall Tfweapon_ParseSetOffense(TextReader *, int, WeaponRecord *);
unsigned __fastcall Tfweapon_ParsePersistentDamage(TextReader *, int, WeaponRecord *);
unsigned __fastcall Tfweapon_ParseSelfDestruct(TextReader *, int, WeaponRecord *);

// Already-bound Tfweapon.c strings
extern char text_1df6e0[]; // ""
extern char text_1df70c[]; // "Explosion type \"%s\" not previously defined\n"
extern char retail_source_path_001df6e4[]; // "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"

// Tfweapon.c string literals owned by 0x5d520 (exact retail bytes; binding proposals recorded)
char text_1df688[] = "";
char retail_source_path_001df68c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1df6b4[] = "Animation type \"%s\" not previously defined";
char text_1df858[] = "IsEnergyWeapon";
char text_1df868[] = "";
char text_1df890[] = "SetDirectDamage";
char text_1df8a0[] = "";
char text_1df8a4[] = "";
char text_1df8a8[] = "CanOnlyShootHumans";
char text_1df8bc[] = "CanOnlyShootNonHumans";
char text_1df8d4[] = "CanShootFlyer";
char text_1df8e4[] = "CanShootGround";
char text_1df8f4[] = "CanShootBuilding";
char text_1df908[] = "CanShootGroundUnit";
char text_1df91c[] = "CanCancelBoosting";
char text_1df930[] = "CanShootIndirect";
char text_1df944[] = "SetAnimation";
char text_1df954[] = "SetSmokeExplosion";
char text_1df968[] = "";
char text_1df96c[] = "SetHitExplosion";
char text_1df97c[] = "SetHitExplosion";
char text_1df9c0[] = "SetFireSound";
char text_1df9d0[] = "";
char text_1df9d4[] = "_Volume_";
char text_1df9e0[] = "SetHitSound";
char text_1df9ec[] = "";
char text_1df9f0[] = "_Volume_";
char text_1df9fc[] = "CopyWeapon";
char text_1dfa08[] = "";
char retail_source_path_001dfa0c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfa34[] = "Couldn't find weapon type with name %s";
char text_1dfab4[] = "IsSmartCollateral";
char text_1dfb30[] = "DefineWeapon";
char retail_source_path_001dfb40[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfb68[] = "Redefining Weapon [%s]";
char text_1dfb80[] = "}";
char text_1dfb84[] = "SetMovement";
char retail_source_path_001dfb90[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfbb8[] = "SetMovement";
char text_1dfbc4[] = "Error parsing %s";
char text_1dfbd8[] = "SetSpeed";
char retail_source_path_001dfbe4[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfc0c[] = "SetSpeed";
char text_1dfc18[] = "Error parsing %s";
char text_1dfc2c[] = "IsEnergyWeapon";
char retail_source_path_001dfc3c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfc64[] = "IsEnergyWeapon";
char text_1dfc74[] = "Error parsing %s";
char text_1dfc88[] = "SetAttributes";
char retail_source_path_001dfc98[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfcc0[] = "SetAttributes";
char text_1dfcd0[] = "Error parsing %s";
char text_1dfce4[] = "SetDirectDamage";
char retail_source_path_001dfcf4[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfd1c[] = "SetDirectDamage";
char text_1dfd2c[] = "Error parsing %s";
char text_1dfd40[] = "CanCancelBoosting";
char retail_source_path_001dfd54[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfd7c[] = "CanCancelBoosting";
char text_1dfd90[] = "Error parsing %s";
char text_1dfda4[] = "CanOnlyShootHumans";
char retail_source_path_001dfdb8[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfde0[] = "CanOnlyShootHumans";
char text_1dfdf4[] = "Error parsing %s";
char text_1dfe08[] = "CanOnlyShootNonHumans";
char retail_source_path_001dfe20[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfe48[] = "CanOnlyShootNonHumans";
char text_1dfe60[] = "Error parsing %s";
char text_1dfe74[] = "CanShootFlyer";
char retail_source_path_001dfe84[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dfeac[] = "CanShootFlyer";
char text_1dfebc[] = "Error parsing %s";
char text_1dfed0[] = "CanShootGround";
char retail_source_path_001dfee0[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dff08[] = "CanShootGround";
char text_1dff18[] = "Error parsing %s";
char text_1dff2c[] = "CanShootBuilding";
char retail_source_path_001dff40[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dff68[] = "CanShootBuilding";
char text_1dff7c[] = "Error parsing %s";
char text_1dff90[] = "CanShootGroundUnit";
char retail_source_path_001dffa4[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1dffcc[] = "CanShootGroundUnit";
char text_1dffe0[] = "Error parsing %s";
char text_1dfff4[] = "CanShootIndirect";
char retail_source_path_001e0008[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0030[] = "CanShootIndirect";
char text_1e0044[] = "Error parsing %s";
char text_1e0058[] = "SetAnimation";
char retail_source_path_001e0068[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0090[] = "SetAnimation";
char text_1e00a0[] = "Error parsing %s";
char text_1e00b4[] = "SetSmokeExplosion";
char retail_source_path_001e00c8[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e00f0[] = "SetSmokeExplosion";
char text_1e0104[] = "Error parsing %s";
char text_1e0118[] = "SetHitExplosion";
char retail_source_path_001e0128[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0150[] = "SetHitExplosion";
char text_1e0160[] = "Error parsing %s";
char text_1e0174[] = "SetOffense";
char retail_source_path_001e0180[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e01a8[] = "SetOffense";
char text_1e01b4[] = "Error parsing %s";
char text_1e01c8[] = "SetFireSound";
char retail_source_path_001e01d8[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0200[] = "SetFireSound";
char text_1e0210[] = "Error parsing %s";
char text_1e0224[] = "SetHitSound";
char retail_source_path_001e0230[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0258[] = "SetHitSound";
char text_1e0264[] = "Error parsing %s";
char text_1e0278[] = "CopyWeapon";
char retail_source_path_001e0284[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e02ac[] = "CopyWeapon";
char text_1e02b8[] = "Error parsing %s";
char text_1e02cc[] = "SetBooster";
char retail_source_path_001e02d8[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0300[] = "SetBooster";
char text_1e030c[] = "Error parsing %s";
char text_1e0320[] = "SetFireExplosion";
char retail_source_path_001e0334[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e035c[] = "SetFireExplosion";
char text_1e0370[] = "Error parsing %s";
char text_1e0384[] = "PersistentDamage";
char retail_source_path_001e0398[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e03c0[] = "PersistentDamage";
char text_1e03d4[] = "Error parsing %s";
char text_1e03e8[] = "IsSmartCollateral";
char retail_source_path_001e03fc[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0424[] = "IsSmartCollateral";
char text_1e0438[] = "Error parsing %s";
char text_1e044c[] = "SetSelfDestruct";
char retail_source_path_001e045c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0484[] = "SetSelfDestruct";
char text_1e0494[] = "Error parsing %s";
char retail_source_path_001e04a8[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e04d0[] = "Unknown token [%s] in weapon file, line %d";
char retail_source_path_001e04fc[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0524[] = "SetMovement";
char text_1e0530[] = "Missing %s line in definition of weapon %s";
char retail_source_path_001e055c[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0584[] = "SetAttributes";
char text_1e0594[] = "Missing %s line in definition of weapon %s";
char retail_source_path_001e05c0[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e05e8[] = "SetSpeed";
char text_1e05f4[] = "Missing %s line in definition of weapon %s";
char retail_source_path_001e0620[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e0648[] = "SetSelfDestruct";
char text_1e0658[] = "Missing %s line in definition of weapon %s";
char retail_source_path_001e0684[] = "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c";
char text_1e06ac[] = "SetOffense";
char text_1e06b8[] = "Missing %s line in definition of weapon %s";
}
static inline unsigned reportParseFailure(TextReader *reader, const char *path,
                                          int line, const char *format, const char *keyword) {
    g_reportFile = path;
    g_reportLine = line;
    Game_Report(1, format, keyword);
    provisional_Tfparse_04a2b0(reader);
    return 0;
}

static inline void reportMissingField(const char *path, int line, const char *format,
                                      const char *field, const char *name) {
    g_reportFile = path;
    g_reportLine = line;
    Game_Report(1, format, field, name);
}

static inline unsigned openArguments(TextReader *reader, const char *keyword) {
    return Tfparse_ExpectKeyword(reader, 1, keyword) && Tfparse_ExpectOpenParen(reader);
}

static inline unsigned readInteger(TextReader *reader, char *token, int *value,
                               const char *expected) {
    if (Tfparse_ReadIntegerToken(reader, token, value))
        return 1;
    Tfparse_ReportExpected(reader, expected, token);
    return 0;
}

static inline unsigned readString(TextReader *reader, char *token, const char *expected) {
    if (Tfparse_ReadStringToken(reader, token, 64))
        return 1;
    Tfparse_ReportExpected(reader, expected, token);
    return 0;
}

static inline ExplosionType *readExplosion(TextReader *reader, char *token) {
    if (!readString(reader, token, text_1df6e0))
        return 0;
    ExplosionType *explosion = ExplosionType_Find(token);
    if (!explosion) {
        g_reportFile = retail_source_path_001df6e4;
        g_reportLine = 303;
        Game_Report(1, text_1df70c, token);
    }
    return explosion;
}

static inline AnimType *readAnimation(TextReader *reader, char *token) {
    if (!readString(reader, token, text_1df688))
        return 0;
    AnimType *animation = AnimType_Find(token);
    if (!animation) {
        g_reportFile = retail_source_path_001df68c;
        g_reportLine = 281;
        Game_Report(1, text_1df6b4, token);
    }
    return animation;
}

extern "C" unsigned __fastcall Tfweapon_ParseWeaponDefinition(TextReader *reader) {
    char token[64];
    while (Tfparse_ReadToken(reader, token, sizeof(token)) &&
           memcmp(token, text_1dfb30, sizeof(text_1dfb30)) == 0) {
        char name[64];
        if (!Tfparse_ExpectOpenParen(reader))
            return 0;
        if (!Tfparse_ReadStringToken(reader, name, sizeof(name)))
            return 0;
        if (!Tfparse_ExpectCloseParen(reader))
            return 0;
        if (!Tfparse_ExpectOpenBrace(reader))
            return 0;

        WeaponRecord *weapon = WeaponType_Find(name);
        if (weapon) {
            g_reportFile = retail_source_path_001dfb40;
            g_reportLine = 1080;
            Game_Report(4, text_1dfb68, name);
            weapon_reset_504f0(weapon);
        } else {
            weapon = weapon_allocate_50670();
        }
        strcpy(weapon->name, name);

        while (Tfparse_ReadToken(reader, token, sizeof(token)) &&
               memcmp(token, text_1dfb80, sizeof(text_1dfb80)) != 0) {
            if (memcmp(token, text_1dfb84, sizeof(text_1dfb84)) == 0) {
                if (tfweapon_movement_5c210(reader, 1, weapon)) {
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dfb90, 1095,
                                          text_1dfbc4, text_1dfbb8);
            }
            if (memcmp(token, text_1dfbd8, sizeof(text_1dfbd8)) == 0) {
                if (Tfweapon_ParseSpeed(reader, 1, weapon)) {
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dfbe4, 1105,
                                          text_1dfc18, text_1dfc0c);
            }
            if (memcmp(token, text_1dfc2c, sizeof(text_1dfc2c)) == 0) {
                if (openArguments(reader, text_1df858)) {
                    char valueToken[64];
                    int value;
                    if (readInteger(reader, valueToken, &value, text_1df868) &&
                        Tfparse_ExpectCloseParen(reader)) {
                        if (value >= 100)
                            value = 100;
                        weapon->energyWeapon = value > 0 ? value : 0;
                        continue;
                    }
                }
                return reportParseFailure(reader, retail_source_path_001dfc3c, 1115,
                                          text_1dfc74, text_1dfc64);
            }
            if (memcmp(token, text_1dfc88, sizeof(text_1dfc88)) == 0) {
                if (Tfweapon_ParseSetAttributes(reader, 1, weapon)) {
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dfc98, 1125,
                                          text_1dfcd0, text_1dfcc0);
            }
            if (memcmp(token, text_1dfce4, sizeof(text_1dfce4)) == 0) {
                if (openArguments(reader, text_1df890)) {
                    char valueToken[64];
                    int damage;
                    int radius;
                    if (readInteger(reader, valueToken, &damage, text_1df8a0) &&
                        readInteger(reader, valueToken, &radius, text_1df8a4) &&
                        Tfparse_ExpectCloseParen(reader)) {
                        weapon->directDamage = damage;
                        weapon->directDamageRadius = radius;
                        continue;
                    }
                }
                return reportParseFailure(reader, retail_source_path_001dfcf4, 1135,
                                          text_1dfd2c, text_1dfd1c);
            }
            if (memcmp(token, text_1dfd40, sizeof(text_1dfd40)) == 0) {
                if (openArguments(reader, text_1df91c) && Tfparse_ExpectCloseParen(reader)) {
                    weapon->canCancelBoosting = 1;
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dfd54, 1145,
                                          text_1dfd90, text_1dfd7c);
            }
            if (memcmp(token, text_1dfda4, sizeof(text_1dfda4)) == 0) {
                if (openArguments(reader, text_1df8a8) && Tfparse_ExpectCloseParen(reader)) {
                    weapon->canOnlyShootHumans = 1;
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dfdb8, 1155,
                                          text_1dfdf4, text_1dfde0);
            }
            if (memcmp(token, text_1dfe08, sizeof(text_1dfe08)) == 0) {
                if (openArguments(reader, text_1df8bc) && Tfparse_ExpectCloseParen(reader)) {
                    weapon->canOnlyShootNonHumans = 1;
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dfe20, 1165,
                                          text_1dfe60, text_1dfe48);
            }
            if (memcmp(token, text_1dfe74, sizeof(text_1dfe74)) == 0) {
                if (openArguments(reader, text_1df8d4) && Tfparse_ExpectCloseParen(reader)) {
                    weapon->canShootFlyers = 1;
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dfe84, 1175,
                                          text_1dfebc, text_1dfeac);
            }
            if (memcmp(token, text_1dfed0, sizeof(text_1dfed0)) == 0) {
                if (openArguments(reader, text_1df8e4) && Tfparse_ExpectCloseParen(reader)) {
                    weapon->canShootGround = 1;
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dfee0, 1185,
                                          text_1dff18, text_1dff08);
            }
            if (memcmp(token, text_1dff2c, sizeof(text_1dff2c)) == 0) {
                if (openArguments(reader, text_1df8f4) && Tfparse_ExpectCloseParen(reader)) {
                    weapon->canShootBuildings = 1;
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dff40, 1195,
                                          text_1dff7c, text_1dff68);
            }
            if (memcmp(token, text_1dff90, sizeof(text_1dff90)) == 0) {
                if (openArguments(reader, text_1df908) && Tfparse_ExpectCloseParen(reader)) {
                    weapon->canShootGroundUnits = 1;
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001dffa4, 1205,
                                          text_1dffe0, text_1dffcc);
            }
            if (memcmp(token, text_1dfff4, sizeof(text_1dfff4)) == 0) {
                if (openArguments(reader, text_1df930) && Tfparse_ExpectCloseParen(reader)) {
                    weapon->canShootIndirect = 1;
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001e0008, 1215,
                                          text_1e0044, text_1e0030);
            }
            if (memcmp(token, text_1e0058, sizeof(text_1e0058)) == 0) {
                if (openArguments(reader, text_1df944)) {
                    char value[64];
                    AnimType *animation = readAnimation(reader, value);
                    if (animation && Tfparse_ExpectCloseParen(reader)) {
                        weapon->animation = animation;
                        continue;
                    }
                }
                return reportParseFailure(reader, retail_source_path_001e0068, 1225,
                                          text_1e00a0, text_1e0090);
            }
            if (memcmp(token, text_1e00b4, sizeof(text_1e00b4)) == 0) {
                if (openArguments(reader, text_1df954)) {
                    char value[64];
                    int interval;
                    if (readInteger(reader, value, &interval, text_1df968)) {
                        ExplosionType *explosion = readExplosion(reader, value);
                        if (explosion && Tfparse_ExpectCloseParen(reader)) {
                            weapon->smokeExplosionInterval = interval;
                            weapon->smokeExplosion = explosion;
                            continue;
                        }
                    }
                }
                return reportParseFailure(reader, retail_source_path_001e00c8, 1235,
                                          text_1e0104, text_1e00f0);
            }
            if (memcmp(token, text_1e0118, sizeof(text_1e0118)) == 0) {
                if (openArguments(reader, text_1df96c)) {
                    char value[64];
                    ExplosionType *explosion = readExplosion(reader, value);
                    if (explosion && Tfparse_ExpectCloseParen(reader)) {
                        weapon->hitExplosion = explosion;
                        continue;
                    }
                }
                return reportParseFailure(reader, retail_source_path_001e0128, 1245,
                                          text_1e0160, text_1e0150);
            }
            if (memcmp(token, text_1e0174, sizeof(text_1e0174)) == 0) {
                if (Tfweapon_ParseSetOffense(reader, 1, weapon)) {
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001e0180, 1255,
                                          text_1e01b4, text_1e01a8);
            }
            if (memcmp(token, text_1e01c8, sizeof(text_1e01c8)) == 0) {
                if (openArguments(reader, text_1df9c0)) {
                    char nameToken[64];
                    char volumeToken[64];
                    int volume;
                    if (readString(reader, nameToken, text_1df9d0) &&
                        readInteger(reader, volumeToken, &volume, text_1df9d4) &&
                        Tfparse_ExpectCloseParen(reader)) {
                        Sound_CreateEffect(&weapon->fireSound, nameToken, volume < 0 ? 80 : volume);
                        continue;
                    }
                }
                return reportParseFailure(reader, retail_source_path_001e01d8, 1265,
                                          text_1e0210, text_1e0200);
            }
            if (memcmp(token, text_1e0224, sizeof(text_1e0224)) == 0) {
                if (openArguments(reader, text_1df9e0)) {
                    char nameToken[64];
                    char volumeToken[64];
                    int volume;
                    if (readString(reader, nameToken, text_1df9ec) &&
                        readInteger(reader, volumeToken, &volume, text_1df9f0) &&
                        Tfparse_ExpectCloseParen(reader)) {
                        Sound_CreateEffect(&weapon->hitSound, nameToken, volume < 0 ? 80 : volume);
                        continue;
                    }
                }
                return reportParseFailure(reader, retail_source_path_001e0230, 1275,
                                          text_1e0264, text_1e0258);
            }
            if (memcmp(token, text_1e0278, sizeof(text_1e0278)) == 0) {
                if (openArguments(reader, text_1df9fc)) {
                    char value[64];
                    if (readString(reader, value, text_1dfa08) && Tfparse_ExpectCloseParen(reader)) {
                        WeaponRecord *source = WeaponType_Find(value);
                        if (source) {
                            String_CopyBounded(value, weapon->name, sizeof(value));
                            *weapon = *source;
                            String_CopyBounded(weapon->name, value, sizeof(weapon->name));
                            continue;
                        }
                        g_reportFile = retail_source_path_001dfa0c;
                        g_reportLine = 918;
                        Game_Report(1, text_1dfa34, value);
                    }
                }
                return reportParseFailure(reader, retail_source_path_001e0284, 1285,
                                          text_1e02b8, text_1e02ac);
            }
            if (memcmp(token, text_1e02cc, sizeof(text_1e02cc)) == 0) {
                if (Tfweapon_ParseBooster(reader, 1, weapon)) {
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001e02d8, 1295,
                                          text_1e030c, text_1e0300);
            }
            if (memcmp(token, text_1e0320, sizeof(text_1e0320)) == 0) {
                if (openArguments(reader, text_1df97c)) {
                    char value[64];
                    ExplosionType *explosion = readExplosion(reader, value);
                    if (explosion && Tfparse_ExpectCloseParen(reader)) {
                        weapon->fireExplosion = explosion;
                        continue;
                    }
                }
                return reportParseFailure(reader, retail_source_path_001e0334, 1305,
                                          text_1e0370, text_1e035c);
            }
            if (memcmp(token, text_1e0384, sizeof(text_1e0384)) == 0) {
                if (Tfweapon_ParsePersistentDamage(reader, 1, weapon)) {
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001e0398, 1315,
                                          text_1e03d4, text_1e03c0);
            }
            if (memcmp(token, text_1e03e8, sizeof(text_1e03e8)) == 0) {
                if (openArguments(reader, text_1dfab4) && Tfparse_ExpectCloseParen(reader)) {
                    weapon->smartCollateral = 1;
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001e03fc, 1325,
                                          text_1e0438, text_1e0424);
            }
            if (memcmp(token, text_1e044c, sizeof(text_1e044c)) == 0) {
                if (Tfweapon_ParseSelfDestruct(reader, 1, weapon)) {
                    continue;
                }
                return reportParseFailure(reader, retail_source_path_001e045c, 1335,
                                          text_1e0494, text_1e0484);
            }
            g_reportFile = retail_source_path_001e04a8;
            g_reportLine = 1342;
            Game_Report(1, text_1e04d0, token, reader->line);
            provisional_Tfparse_04a2b0(reader);
            return 0;
        }

        const int movement = weapon->movement;
        const unsigned unsetFloat = 0xbf800000u;
        if (movement == -1) {
            reportMissingField(retail_source_path_001e04fc, 1352,
                               text_1e0530, text_1e0524, weapon->name);
            return 0;
        }

        if (movement != 5) {
            if (weapon->attribute44 == unsetFloat && weapon->attribute50 == -1 &&
                weapon->firingInterval == -1 && weapon->attribute58 == -1) {
                reportMissingField(retail_source_path_001e055c, 1369,
                                   text_1e0594, text_1e0584, weapon->name);
                provisional_Tfparse_04a2b0(reader);
                return 0;
            }
            if (weapon->speed64 == unsetFloat && weapon->speed68 == unsetFloat &&
                weapon->speed6c == unsetFloat && weapon->speed70 == -1) {
                reportMissingField(retail_source_path_001e05c0, 1387,
                                   text_1e05f4, text_1e05e8, weapon->name);
                provisional_Tfparse_04a2b0(reader);
                return 0;
            }
        } else if (!weapon->hasSelfDestruct) {
            reportMissingField(retail_source_path_001e0620, 1394,
                               text_1e0658, text_1e0648, weapon->name);
            provisional_Tfparse_04a2b0(reader);
            return 0;
        }
        if (weapon->offense == -1) {
            reportMissingField(retail_source_path_001e0684, 1401,
                               text_1e06b8, text_1e06ac, weapon->name);
            provisional_Tfparse_04a2b0(reader);
            return 0;
        }
    }
    return 1;
}

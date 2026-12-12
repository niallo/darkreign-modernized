// Behavioral reconstruction candidate for decoded GOG 2.1.0.46 DKREIGN.EXE.
// Target: RVA [0x93f10, 0x945dd) (1741 bytes), provisional_sub_93f10 (Tfunit.c AddPart block parser).
// Profile: vc42-squad (/Gr default __fastcall).

#include <stdlib.h>
#include <string.h>
#include "game_error.h"
#include "game_report.h"
#include "part_type.h"

struct TextReader;
struct HealthExplosion;

struct PartSprite {
    unsigned char unknown00[0x14c];
    int field14c;
};

struct PartWeaponSlot {
    WeaponDefinition *weapon;
    int fireFrame;
    int animIndex;
};

struct UnitPartType {
    char spriteFilename[16];
    PartSprite *sprite;
    int moveAnimation;
    int standingAnimation;
    int defaultFireAnimation;
    PartWeaponSlot weapons[4];
    int weaponCount;
    int rotationRate;
    int rotationalArc;
    int scanDelay;
    HealthExplosion *healthExplosions;
};

struct TfunitType {
    int index;
    char name[64];
    char symbol[64];
    unsigned char unknown84[0xce4 - 0x84];
    unsigned int flags;
    unsigned int flags2;
    unsigned char unknowncec[0xd98 - 0xcec];
    int unitClass;
    unsigned char unknownd9c[0xeec - 0xd9c];
    WeaponDefinition *shredderWeapon;
};

extern "C" {
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;

// Retail float constant at RVA 0x1b2380 (0x47360b61 = 46603.37890625f = 16777216.0f / 360.0f)
extern const float g_tfunitDegreesToBinaryAngle = 16777216.0f / 360.0f;

// Retail Tfunit.c source path copies (present in config/bindings.json without leading underscore)
extern const char retail_source_path_001f1b94[];
extern const char retail_source_path_001f1bdc[];
extern const char retail_source_path_001f1c20[];
extern const char retail_source_path_001f1c54[];
extern const char retail_source_path_001f1ca8[];
extern const char retail_source_path_001f1cf8[];
extern const char retail_source_path_001f1d48[];
extern const char retail_source_path_001f1d98[];
extern const char retail_source_path_001f1de4[];
extern const char retail_source_path_001f1e18[];
extern const char retail_source_path_001f1e68[];
extern const char retail_source_path_001f1e9c[];
extern const char retail_source_path_001f1ef4[];
extern const char retail_source_path_001f1f40[];
extern const char retail_source_path_001f1f8c[];
extern const char retail_source_path_001f1fcc[];

// Retail keyword and diagnostic string copies in .data (0x1f1b6c .. 0x1f1ff0)
extern const char g_tfunitCloseBrace[] = "}";                                                  // RVA 0x1f1b6c
extern const char g_tfunitSetRotationRate[] = "SetRotationRate";                                // RVA 0x1f1b70
extern const char g_tfunitSetRotationalArc[] = "SetRotationalArc";                              // RVA 0x1f1b80
extern const char g_tfunitExpectedIntArc[] = "Expected Integer";                                // RVA 0x1f1bb8
extern const char g_tfunitSetScanDelay[] = "SetScanDelay";                                      // RVA 0x1f1bcc
extern const char g_tfunitExpectedIntScan[] = "Expected Integer";                               // RVA 0x1f1c00
extern const char g_tfunitSetImage[] = "SetImage";                                              // RVA 0x1f1c14
extern const char g_tfunitExpectedStrImage[] = "Expected String";                               // RVA 0x1f1c44
extern const char g_tfunitTooManyImages[] = "Unit Type %s '%s' has too many images per part";   // RVA 0x1f1c78
extern const char g_tfunitSpriteRequired[] = "Sprite file is required";                         // RVA 0x1f1ccc
extern const char g_tfunitSetMoveAnimation[] = "SetMoveAnimation";                              // RVA 0x1f1ce4
extern const char g_tfunitExpectedIntMove[] = "Expected Integer";                               // RVA 0x1f1d1c
extern const char g_tfunitSetStandingAnimation[] = "SetStandingAnimation";                      // RVA 0x1f1d30
extern const char g_tfunitExpectedIntStanding[] = "Expected Integer";                           // RVA 0x1f1d6c
extern const char g_tfunitSetDefaultFireAnimation[] = "SetDefaultFireAnimation";                // RVA 0x1f1d80
extern const char g_tfunitExpectedIntFire[] = "Expected Integer";                               // RVA 0x1f1dbc
extern const char g_tfunitSetHealthExplosion[] = "SetHealthExplosion";                          // RVA 0x1f1dd0
extern const char g_tfunitExpectedStrHealth[] = "Expected String";                              // RVA 0x1f1e08
extern const char g_tfunitExplosionNotDefined[] = "Explosion type %s not defined\n";            // RVA 0x1f1e3c
extern const char g_tfunitAddWeapon[] = "AddWeapon";                                            // RVA 0x1f1e5c
extern const char g_tfunitExpectedStrWeapon[] = "Expected String";                              // RVA 0x1f1e8c
extern const char g_tfunitDecoyWeaponError[] = "Weapons cannot be added to parts of a DECOY unit!"; // RVA 0x1f1ec0
extern const char g_tfunitWeaponNotFound[] = "Couldn't find weapon type with name %s";          // RVA 0x1f1f18
extern const char g_tfunitOnlyOneShredder[] = "Only one SHREDDER is allowed per unit";          // RVA 0x1f1f64
extern const char g_tfunitTooManyWeapons[] = "Too many weapons in part";                        // RVA 0x1f1fb0
extern const char g_tfunitUnknownPartString[] = "Unknown String in Part Definition : '%s'";     // RVA 0x1f1ff0

// Claimed / bound callees
UnitPartType *__fastcall provisional_sub_673a0();
int __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
int __fastcall Tfparse_ReadToken(TextReader *reader, char *buffer, int capacity);
int __fastcall Tfparse_ReadFloatList(TextReader *reader, float *values, int count);
int __fastcall Tfparse_ReadIntegerList(TextReader *reader, int *values, int count);
int __fastcall Tfparse_ReadString(TextReader *reader, char *buffer, int capacity);
int __fastcall Tfparse_ReadStringList(TextReader *reader, char **values, int count, int capacity);
void __fastcall String_CopyBounded(char *dst, const char *src, int capacity);
PartSprite *__fastcall Textfile_LoadSprite(const char *filename);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);
ExplosionType *__fastcall ExplosionType_Find(const char *name);
int __fastcall HealthExplosion_Insert(HealthExplosion **head, int threshold, int alwaysFlag, ExplosionType *effect);
void __fastcall provisional_Tfparse_04a2b0(TextReader *reader);
int __fastcall PartType_Validate(UnitPartType *part);

// Unbound callee (RVA 0x0506d0, recorded in missing_bindings)
WeaponDefinition *__fastcall WeaponType_Find(const char *name);
}

extern "C" UnitPartType *__fastcall provisional_sub_93f10(TextReader *reader, TfunitType *unitType) {
    char token[64];
    char argBuf[6][64];
    char *args[6];
    char imagePath[260];
    float rateDegrees;
    int arcDegrees;
    UnitPartType *part;

    args[0] = argBuf[0];
    args[1] = argBuf[1];
    args[2] = argBuf[2];
    args[3] = argBuf[3];
    args[4] = argBuf[4];
    args[5] = argBuf[5];

    part = provisional_sub_673a0();
    if (!part) {
        return 0;
    }

    if (!Tfparse_ExpectOpenBrace(reader)) {
        return 0;
    }

    while (Tfparse_ReadToken(reader, token, 64)) {
        if (memcmp(token, g_tfunitCloseBrace, 2) == 0) {
            break;
        }
        if (memcmp(token, g_tfunitSetRotationRate, 16) == 0) {
            if (!Tfparse_ReadFloatList(reader, &rateDegrees, 1)) {
                return 0;
            }
            part->rotationRate = ((int)(rateDegrees * g_tfunitDegreesToBinaryAngle)) & 0xffffff;
        } else if (memcmp(token, g_tfunitSetRotationalArc, 17) == 0) {
            if (!Tfparse_ReadIntegerList(reader, &arcDegrees, 1)) {
                g_errorFile = retail_source_path_001f1b94;
                g_errorLine = 1037;
                Game_Error(2, g_tfunitExpectedIntArc);
                return 0;
            }
            part->rotationalArc = ((int)((float)arcDegrees * g_tfunitDegreesToBinaryAngle)) & 0xffffff;
        } else if (memcmp(token, g_tfunitSetScanDelay, 13) == 0) {
            if (!Tfparse_ReadIntegerList(reader, &part->scanDelay, 1)) {
                g_errorFile = retail_source_path_001f1bdc;
                g_errorLine = 1043;
                Game_Error(2, g_tfunitExpectedIntScan);
                return 0;
            }
        } else if (memcmp(token, g_tfunitSetImage, 9) == 0) {
            if (!Tfparse_ReadString(reader, imagePath, 260)) {
                g_errorFile = retail_source_path_001f1c20;
                g_errorLine = 1049;
                Game_Error(2, g_tfunitExpectedStrImage);
                return 0;
            }
            if (part->spriteFilename[0] != '\0') {
                g_reportFile = retail_source_path_001f1c54;
                g_reportLine = 1051;
                Game_Report(1, g_tfunitTooManyImages, unitType->name, unitType->symbol);
            } else {
                String_CopyBounded(part->spriteFilename, imagePath, 13);
                part->sprite = Textfile_LoadSprite(part->spriteFilename);
                if (!part->sprite) {
                    g_tfparseErrorFile = retail_source_path_001f1ca8;
                    g_tfparseErrorLine = 1056;
                    Tfparse_ReportError(reader, g_tfunitSpriteRequired);
                }
            }
            if (part->sprite->field14c != 0) {
                unitType->flags2 |= 1;
            }
        } else if (memcmp(token, g_tfunitSetMoveAnimation, 17) == 0) {
            if (!Tfparse_ReadIntegerList(reader, &part->moveAnimation, 1)) {
                g_errorFile = retail_source_path_001f1cf8;
                g_errorLine = 1068;
                Game_Error(2, g_tfunitExpectedIntMove);
                return 0;
            }
        } else if (memcmp(token, g_tfunitSetStandingAnimation, 21) == 0) {
            if (!Tfparse_ReadIntegerList(reader, &part->standingAnimation, 1)) {
                g_errorFile = retail_source_path_001f1d48;
                g_errorLine = 1073;
                Game_Error(2, g_tfunitExpectedIntStanding);
                return 0;
            }
        } else if (memcmp(token, g_tfunitSetDefaultFireAnimation, 24) == 0) {
            if (!Tfparse_ReadIntegerList(reader, &part->defaultFireAnimation, 1)) {
                g_errorFile = retail_source_path_001f1d98;
                g_errorLine = 1078;
                Game_Error(2, g_tfunitExpectedIntFire);
                return 0;
            }
        } else if (memcmp(token, g_tfunitSetHealthExplosion, 19) == 0) {
            if (!Tfparse_ReadStringList(reader, args, 3, 64)) {
                g_errorFile = retail_source_path_001f1de4;
                g_errorLine = 1085;
                Game_Error(2, g_tfunitExpectedStrHealth);
                return 0;
            }
            ExplosionType *explosion = ExplosionType_Find(args[1]);
            if (!explosion) {
                g_reportFile = retail_source_path_001f1e18;
                g_reportLine = 1089;
                Game_Report(1, g_tfunitExplosionNotDefined, args[1]);
                return 0;
            }
            int alwaysFlag = (args[2][0] == 'A' || args[2][0] == 'a') ? 1 : 0;
            int threshold = atoi(args[0]);
            if (!HealthExplosion_Insert(&part->healthExplosions, threshold, alwaysFlag, explosion)) {
                return 0;
            }
        } else if (memcmp(token, g_tfunitAddWeapon, 10) == 0) {
            if (!Tfparse_ReadStringList(reader, args, 3, 64)) {
                g_errorFile = retail_source_path_001f1e68;
                g_errorLine = 1102;
                Game_Error(2, g_tfunitExpectedStrWeapon);
                return 0;
            }
            if (unitType->unitClass == 1) {
                g_reportFile = retail_source_path_001f1e9c;
                g_reportLine = 1105;
                Game_Report(1, g_tfunitDecoyWeaponError);
                provisional_Tfparse_04a2b0(reader);
                return 0;
            }
            part->weapons[part->weaponCount].weapon = WeaponType_Find(args[0]);
            if (!part->weapons[part->weaponCount].weapon) {
                g_reportFile = retail_source_path_001f1ef4;
                g_reportLine = 1111;
                Game_Report(1, g_tfunitWeaponNotFound, args[0]);
                provisional_Tfparse_04a2b0(reader);
                return 0;
            }
            if (part->weapons[part->weaponCount].weapon->mode == 4) {
                if (unitType->flags & 0x10000) {
                    g_reportFile = retail_source_path_001f1f40;
                    g_reportLine = 1120;
                    Game_Report(1, g_tfunitOnlyOneShredder);
                    provisional_Tfparse_04a2b0(reader);
                    return 0;
                }
                unitType->flags |= 0x10000;
                unitType->shredderWeapon = part->weapons[part->weaponCount].weapon;
                part->weapons[part->weaponCount].weapon = 0;
            } else {
                if (part->weaponCount >= 4) {
                    g_reportFile = retail_source_path_001f1f8c;
                    g_reportLine = 1130;
                    Game_Report(1, g_tfunitTooManyWeapons);
                    provisional_Tfparse_04a2b0(reader);
                    return 0;
                }
                part->weapons[part->weaponCount].fireFrame = atoi(args[1]);
                part->weapons[part->weaponCount].animIndex = atoi(args[2]);
                part->weaponCount++;
            }
        } else {
            g_reportFile = retail_source_path_001f1fcc;
            g_reportLine = 1143;
            Game_Report(1, g_tfunitUnknownPartString, token);
            provisional_Tfparse_04a2b0(reader);
            return 0;
        }
    }

    return PartType_Validate(part) ? part : 0;
}

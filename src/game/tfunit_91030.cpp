#include <cstddef>
// Reconstructed behavioral candidate for 0x91030 (Tfunit.c routine at 0x91030)
// Target: GOG 2.1.0.46 DKREIGN.EXE [0x91030, 0x93f0c) (11996 bytes)
// Profile: vc42-squad

#include <stdlib.h>
#include <string.h>

struct TextReader;

struct Sprite {
    unsigned char pad000[0x14c];
    int expansionFlag; // +0x14c
};

struct PartType {
    unsigned char pad00[0x10];
    Sprite *sprite; // +0x10
};

struct SoundSlot {
    unsigned char raw[0x10];
};

struct BuildingSrcDst {
    char srcName[0x40]; // +0x00
    char dstName[0x48]; // +0x40
    int value;          // +0x88
}; // size 0x8c

struct ResourceTransport {
    int val0; // +0x00
    int val1; // +0x04
    int val2; // +0x08
}; // size 0x0c

struct UnitType {
    unsigned char pad000[0x04];
    char name[0x40];                      // +0x04
    char description[0x40];               // +0x44
    char menuImageName[0x10];             // +0x84
    Sprite *menuSprite;                   // +0x94
    char shadowImageName[0x10];           // +0x98
    Sprite *shadowSprite;                 // +0xa8
    char effectsName[0x40];               // +0xac
    void *effects;                        // +0xec
    int moveMode;                         // +0xf0
    int moveLevel;                        // +0xf4
    int defaultAttackMode;                // +0xf8
    unsigned char defenseType;            // +0xfc
    unsigned char pad0fd[3];
    int vulnerability;                    // +0x100
    unsigned char hitSize;                // +0x104
    unsigned char pad105[3];
    int selectSoundCount;                 // +0x108
    SoundSlot selectSounds[4];            // +0x10c
    int responseSoundCount;               // +0x14c
    SoundSlot responseSounds[4];          // +0x150
    int msgConstruct;                     // +0x190
    int msgCharged;                       // +0x194
    int commandPointLoad;                 // +0x198
    int strength;                         // +0x19c
    unsigned char pad1a0[4];
    int stealTime;                        // +0x1a4
    unsigned short cost0;                 // +0x1a8
    unsigned short cost1;                 // +0x1aa
    unsigned char physics0;               // +0x1ac
    unsigned char physics1;               // +0x1ad
    unsigned char seeingRange;            // +0x1ae
    unsigned char carry0;                 // +0x1af
    unsigned char carry1;                 // +0x1b0
    unsigned char pad1b1[3];
    int buildingSrcDstCount;              // +0x1b4
    BuildingSrcDst buildingSrcDst[20];    // +0x1b8 .. +0xca8 (20 * 0x8c = 0xaf0)
    ResourceTransport resourceTransport[5]; // +0xca8 .. +0xce4 (5 * 0x0c = 0x3c)
    unsigned int flags;                   // +0xce4
    unsigned int extFlags;                // +0xce8
    int losMaskRequired;                  // +0xcec
    int losMaskRequiredAlly;              // +0xcf0
    int losMaskLasts;                     // +0xcf4
    int controlMaskRequired;              // +0xcf8
    int controlMaskRequiredAlly;          // +0xcfc
    int controlMaskLasts;                 // +0xd00
    int controlMaskTakenByAlly;           // +0xd04
    int controlMaskTakenByNeutral;        // +0xd08
    int controlMaskTakenByEnemy;          // +0xd0c
    int retrainingTime;                   // +0xd10
    int uncontrolledProvokedBehaviour;    // +0xd14
    int uncontrolledProvokedRadius;       // +0xd18
    int wander[5];                        // +0xd1c .. +0xd2c
    int maskGiven;                        // +0xd30
    int radiusGiven;                      // +0xd34
    int processEvery;                     // +0xd38
    int tactAI0;                          // +0xd3c
    int tactAI1;                          // +0xd40
    int tactAI2;                          // +0xd44
    int empRange;                         // +0xd48
    int empDisableTime;                   // +0xd4c
    int empBlastDelay;                    // +0xd50
    int empRefireDelay;                   // +0xd54
    SoundSlot empSound;                   // +0xd58
    int empAnimSection;                   // +0xd68
    void *empExplosion;                   // +0xd6c
    int selfHealParam;                    // +0xd70
    float selfHealRate;                   // +0xd74
    int terraformRadius;                  // +0xd78
    int terraformTile;                    // +0xd7c
    SoundSlot terraformSound;             // +0xd80
    int terraformAnimSection;             // +0xd90
    void *terraformExplosion;             // +0xd94
    int isDecoy;                          // +0xd98
    char decoyName[0x44];                 // +0xd9c
    int decoyValue;                       // +0xde0
    int sabotage[3];                      // +0xde4 .. +0xdec
    int powerSpike0;                      // +0xdf0
    int powerSpike2;                      // +0xdf4
    int powerSpike3;                      // +0xdf8
    int powerSpike1;                      // +0xdfc
    char grabName[0x44];                  // +0xe00
    int grabValue;                        // +0xe44
    int spy[3];                           // +0xe48 .. +0xe50
    char alternateName[0x44];             // +0xe54
    int alternateValue;                   // +0xe98
    char veteranName[0x44];               // +0xe9c
    int veteranValue1;                    // +0xee0
    int veteranValue2;                    // +0xee4
    int chargeWeaponTime;                 // +0xee8
    unsigned char padeec[4];
    int rundownAttack;                    // +0xef0
    int rundownDefence;                   // +0xef4
    SoundSlot rundownSquishSound;         // +0xef8
    int phase0;                           // +0xf08
    int phase1;                           // +0xf0c
    char phaseName[0x4c];                 // +0xf10
    int phase3;                           // +0xf5c
    void *morphUnitExplosion;             // +0xf60
    int morphUnitValue;                   // +0xf64
    void *morphOverlayExplosion;          // +0xf68
    int morphOverlayValue;                // +0xf6c
    int transportLoadAngle;               // +0xf70
    int transportLoadParam;               // +0xf74
    int transportUnloadAngle;             // +0xf78
    int transportUnloadParam;             // +0xf7c
    int idleAnimMin0;                     // +0xf80
    int idleAnimMax0;                     // +0xf84
    int idleAnimMin1;                     // +0xf88
    int idleAnimMax1;                     // +0xf8c
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_partCount[4];
#endif
    int partCount;                        // +0xf90
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_parts[4];
#endif
    PartType *parts[3];                   // +0xf94 .. +0xf9c
    unsigned char side;                   // +0xfa0
    unsigned char padfa1;
    short reqFlag0;                       // +0xfa2
    unsigned char reqData1[0x10];         // +0xfa4
    unsigned char reqData2[0x10];         // +0xfb4
    short reqFlag3;                       // +0xfc4
    short reqFlag4;                       // +0xfc6
};

extern "C" {

#ifdef DR_PORT_LP64
// The definition parser and transfer logic must agree on the animation fields.
static_assert(offsetof(UnitType, transportLoadAngle) == 3996);
#endif

// Bound globals
extern const char *g_errorFile;        // 0x318ac4
extern int g_errorLine;                // 0x318ac8
extern const char *g_reportFile;       // 0x327608
extern int g_reportLine;               // 0x32772c
extern int g_tfparseErrorLine;         // 0x332fb4
extern const char *g_tfparseErrorFile; // 0x332fb8
extern int g_tacticsPostInitFlag;      // 0x34d704

// Bound callees
int __fastcall Textfile_ParseRequirements(TextReader *reader, int mode, short *out0, void *out1, void *out2, short *out3, short *out4); // 0x004420
Sprite *__fastcall Textfile_LoadSprite(const char *name);                                           // 0x004b20
int __fastcall Sprite_GetFrameCount(Sprite *sprite);                                                // 0x023810
int __fastcall Sprite_MatchesFrameLayout(Sprite *a, Sprite *b);                                     // 0x023c50
void __fastcall Sound_CreateEffect(SoundSlot *dst, const char *name, int volume);                // 0x033030
void __fastcall provisional_sub_40dd0(const char *src, char *dst, int maxLen, int flag);            // 0x040dd0
int __fastcall Tfparse_ReadToken(TextReader *reader, char *buf, int maxLen);                        // 0x046f90
int __fastcall Tfparse_PeekToken(TextReader *reader, char *buf, int maxLen);                        // 0x0471e0
int __fastcall Tfparse_ReadIntegerList(TextReader *reader, int *outVals, int count);                // 0x047220
int __fastcall Tfparse_ReadString(TextReader *reader, char *buf, int maxLen);                       // 0x047660
int __fastcall Tfparse_ReadStringList(TextReader *reader, char **outPtrs, int count, int bufSize);  // 0x047840
int __fastcall Tfparse_ExpectOpenParen(TextReader *reader);                                         // 0x0488f0
int __fastcall Tfparse_ExpectCloseParen(TextReader *reader);                                        // 0x0489a0
int __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);                                         // 0x048a50
int __fastcall Tfparse_ExpectCloseBrace(TextReader *reader);                                        // 0x048b00
void __fastcall provisional_Tfparse_04a2b0(TextReader *reader);                                     // 0x04a2b0
void __cdecl Tfparse_ReportError(TextReader *reader, const char *fmt, ...);                         // 0x04a2e0
void *__fastcall ExplosionType_Find(const char *name);                                              // 0x052dc0
unsigned char __fastcall Textfile_FindDefense(const char *name);                                    // 0x057aa0
void __cdecl Game_Report(int level, const char *fmt, ...);                                          // 0x061c90
void *__fastcall provisional_sub_638b0(const char *name);                                           // 0x0638b0
extern void *g_drUnitMsgConstruct[200];
extern void *g_drUnitMsgCharged[200];
int __fastcall Unit_MoveLevelForType(int moveMode);                                                 // 0x06cf30
void __fastcall UnitType_ReleaseSprites(UnitType *unit);                                            // 0x0721c0
void __fastcall provisional_Unitinit_c_routine_at_0x723d0(UnitType *unit);                          // 0x0723d0
UnitType *__fastcall provisional_Unitinit_c_routine_at_0x72790(void);                               // 0x072790
UnitType *__fastcall provisional_Unitinit_c_routine_at_0x72810(const char *name);                   // 0x072810
int __fastcall UnitType_Validate(UnitType *unit);                             // 0x074000
void __cdecl Game_Error(int level, const char *fmt, ...);                                           // 0x0809b0
char *__fastcall String_CopyBounded(char *dst, const char *src, unsigned int maxLen);               // 0x0aafa0

// Unbound callees (recorded in missing_bindings for integration parent review)
void *__fastcall Effects_FindByName(const char *name);                                           // 0x016210
void __fastcall StartList_AddEntry(int side, UnitType *unit, int defaultUnitCount);              // 0x055130
void __fastcall Mp_RegisterUnitEquivalents(UnitType *unit, char (*equivNames)[64], int equivCount);      // 0x055460
void __fastcall Mp_ClearUnitEquivalents(UnitType *unit);                                              // 0x0554f0
PartType *__fastcall provisional_sub_93f10(TextReader *reader, UnitType *unit);                     // 0x093f10

} // extern "C"

extern "C" const char retail_source_path_001efe0c[]; // "D:\\Dev\\Projects\\DarkReign\\Tfunit.c" at 0x1efe0c
extern "C" const float g_tfunitDegreesToBinaryAngle;      // 46603.37890625f (0x47360b61) at 0x1b2380
#define kTfunitFile retail_source_path_001efe0c
#define kDegToByteAngle g_tfunitDegreesToBinaryAngle

#define GAME_ERROR_AT(line, msg)              \
    do {                                      \
        g_errorFile = kTfunitFile;            \
        g_errorLine = (line);                 \
        Game_Error(2, (msg));                 \
    } while (0)

#define TFPARSE_ERR_LOC(line)                 \
    (g_tfparseErrorFile = kTfunitFile, g_tfparseErrorLine = (line), Tfparse_ReportError)

#define GAME_REPORT_LOC(line)                 \
    (g_reportFile = kTfunitFile, g_reportLine = (line), Game_Report)

extern "C" int __fastcall provisional_sub_91030(TextReader *reader) {
    char equivNames[6][64];
    char strBufs[6][64];
    char *strPtrs[6];
    char subToken[64];
    char token[64];
    int vals[5];
    int defaultUnit;
    int equivCount;
    int i;
    UnitType *unit;

    defaultUnit = 0;
    equivCount = 0;

    for (i = 0; i < 6; ++i) {
        strPtrs[i] = strBufs[i];
    }

    if (!Tfparse_ReadString(reader, token, 64)) {
        return 0;
    }

    unit = provisional_Unitinit_c_routine_at_0x72810(token);
    if (unit != 0) {
        GAME_REPORT_LOC(0x105)( 4, "Redefining unit [%s]", token);
        Mp_ClearUnitEquivalents(unit);
        UnitType_ReleaseSprites(unit);
        provisional_Unitinit_c_routine_at_0x723d0(unit);
    } else {
        unit = provisional_Unitinit_c_routine_at_0x72790();
        if (unit == 0) {
            return 0;
        }
    }

    String_CopyBounded(unit->name, token, 64);

    if (!Tfparse_ExpectOpenBrace(reader)) {
        return 0;
    }

    while (Tfparse_ReadToken(reader, token, 64)) {
        if (strcmp(token, "}") == 0) {
            if (unit->shadowSprite != 0 && unit->partCount >= 1 && unit->parts[0]->sprite != 0) {
                if (!Sprite_MatchesFrameLayout(unit->shadowSprite, unit->parts[0]->sprite) &&
                    Sprite_GetFrameCount(unit->shadowSprite) != 1) {
                    TFPARSE_ERR_LOC(0x123)(
                        reader,
                        "Shadow sprite must have same geometry as base part's sprite in unit type [%s], or must have exactly one frame",
                        unit->name
                    );
                }
            }
            break;
        } else if (strcmp(token, "SetDescription") == 0) {
            char descBuf[80];
            if (!Tfparse_ReadString(reader, descBuf, 80)) {
                GAME_ERROR_AT(0x12c, "Expected String");
                return 0;
            }
            provisional_sub_40dd0(descBuf, unit->description, 64, 1);
        } else if (strcmp(token, "SetMenuImage") == 0) {
            char imgBuf[64];
            if (!Tfparse_ReadString(reader, imgBuf, 64)) {
                GAME_ERROR_AT(0x132, "Expected String");
                return 0;
            }
            if (unit->menuImageName[0] != '\0') {
                TFPARSE_ERR_LOC(0x134)( reader, "Unit Type %s '%s' has too many menu images", unit->name, unit->description);
            } else {
                String_CopyBounded(unit->menuImageName, imgBuf, 13);
                unit->menuSprite = Textfile_LoadSprite(unit->menuImageName);
                if (unit->menuSprite == 0) {
                    TFPARSE_ERR_LOC(0x139)( reader, "Sprite file is required");
                }
            }
            if (unit->menuSprite->expansionFlag != 0) {
                unit->extFlags |= 1;
            }
        } else if (strcmp(token, "SetShadowImage") == 0) {
            char imgBuf[64];
            if (!Tfparse_ReadString(reader, imgBuf, 64)) {
                GAME_ERROR_AT(0x146, "Expected String");
                return 0;
            }
            if (unit->shadowImageName[0] != '\0') {
                TFPARSE_ERR_LOC(0x148)( reader, "Unit Type %s '%s' has too many shadow images", unit->name, unit->description);
            } else {
                String_CopyBounded(unit->shadowImageName, imgBuf, 13);
                unit->shadowSprite = Textfile_LoadSprite(unit->shadowImageName);
                if (unit->shadowSprite == 0) {
                    TFPARSE_ERR_LOC(0x14d)( reader, "Sprite file is required");
                }
            }
            if (unit->shadowSprite->expansionFlag != 0) {
                unit->extFlags |= 1;
            }
        } else if (strcmp(token, "SetSelectSounds") == 0) {
            int count = Tfparse_ReadStringList(reader, strPtrs, 4, 64);
            unit->selectSoundCount = count;
            for (i = 0; i < count; ++i) {
                Sound_CreateEffect(&unit->selectSounds[i], strBufs[i], 0x50);
            }
        } else if (strcmp(token, "SetResponseSounds") == 0) {
            int count = Tfparse_ReadStringList(reader, strPtrs, 4, 64);
            unit->responseSoundCount = count;
            for (i = 0; i < count; ++i) {
                Sound_CreateEffect(&unit->responseSounds[i], strBufs[i], 0x50);
            }
        } else if (strcmp(token, "SetMsgConstruct") == 0) {
            char msgBuf[260];
            if (!Tfparse_ReadString(reader, msgBuf, 260)) {
                GAME_ERROR_AT(0x16a, "Expected String");
                return 0;
            }
            void *msgPtr = provisional_sub_638b0(msgBuf);
            int uIdx = *reinterpret_cast<int *>(unit->pad000);
            if (uIdx >= 0 && uIdx < 200) g_drUnitMsgConstruct[uIdx] = msgPtr;
            unit->msgConstruct = (msgPtr != 0) ? 1 : 0;
        } else if (strcmp(token, "SetMsgCharged") == 0) {
            char msgBuf[260];
            if (!Tfparse_ReadString(reader, msgBuf, 260)) {
                GAME_ERROR_AT(0x173, "Expected String");
                return 0;
            }
            void *msgPtr = provisional_sub_638b0(msgBuf);
            int uIdx = *reinterpret_cast<int *>(unit->pad000);
            if (uIdx >= 0 && uIdx < 200) g_drUnitMsgCharged[uIdx] = msgPtr;
            unit->msgCharged = (msgPtr != 0) ? 1 : 0;
        } else if (strcmp(token, "SetCommandPointLoad") == 0) {
            if (!Tfparse_ReadIntegerList(reader, &unit->commandPointLoad, 1)) {
                GAME_ERROR_AT(0x179, "Expected Integer");
                return 0;
            }
        } else if (strcmp(token, "SetSide") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 1)) {
                GAME_ERROR_AT(0x17d, "Expected Integer");
                return 0;
            }
            unit->side = (unsigned char)vals[0];
        } else if (strcmp(token, "SetDefaultUnit") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 1)) {
                GAME_ERROR_AT(0x183, "Expected Integer");
                return 0;
            }
            defaultUnit = vals[0];
        } else if (strcmp(token, "SetEquivalentUnit") == 0) {
            if (equivCount < 6) {
                if (!Tfparse_ReadString(reader, equivNames[equivCount++], 64)) {
                    GAME_ERROR_AT(0x18a, "Expected String");
                    return 0;
                }
            } else {
                TFPARSE_ERR_LOC(0x18d)( reader, "Too many equivalents for a unit");
            }
        } else if (strcmp(token, "SetCost") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 2)) {
                GAME_ERROR_AT(0x192, "Expected Integer");
                return 0;
            }
            unit->cost0 = (unsigned short)vals[0];
            unit->cost1 = (unsigned short)vals[1];
        } else if (strcmp(token, "SetStealTime") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 1)) {
                GAME_ERROR_AT(0x198, "Expected Integer");
                return 0;
            }
            unit->stealTime = (vals[0] > 0) ? vals[0] : 0;
        } else if (strcmp(token, "UseEffects") == 0) {
            if (!Tfparse_ReadString(reader, unit->effectsName, 64)) {
                GAME_ERROR_AT(0x19d, "Expected String");
                return 0;
            }
            unit->effects = Effects_FindByName(unit->effectsName);
            if (unit->effects == 0) {
                TFPARSE_ERR_LOC(0x1a0)( reader, "Unable to find effects [%s]", unit->effectsName);
            }
        } else if (strcmp(token, "SetMoveMode") == 0) {
            char modeBuf[64];
            if (!Tfparse_ReadString(reader, modeBuf, 64)) {
                GAME_ERROR_AT(0x1a8, "Expected String");
                return 0;
            }
            if (strcmp(modeBuf, "Fly") == 0) {
                unit->moveMode = 0;
            } else if (strcmp(modeBuf, "Hover") == 0) {
                unit->moveMode = 1;
            } else if (strcmp(modeBuf, "Fixed") == 0) {
                unit->moveMode = 2;
            } else if (strcmp(modeBuf, "Ground") == 0) {
                unit->moveMode = 3;
            } else if (strcmp(modeBuf, "Tunnel") == 0) {
                unit->moveMode = 4;
            } else {
                TFPARSE_ERR_LOC(0x1b4)( reader, "Invalid movement mode : expected FLY, HOVER, FIXED, GROUND or TUNNEL");
            }
            unit->moveLevel = Unit_MoveLevelForType(unit->moveMode);
        } else if (strcmp(token, "SetDefaultAttackMode") == 0) {
            char modeBuf[64];
            if (!Tfparse_ReadString(reader, modeBuf, 64)) {
                GAME_ERROR_AT(0x1bf, "Expected String");
                return 0;
            }
            if (strcmp(modeBuf, "Fire") == 0) {
                unit->defaultAttackMode = 0;
            } else if (strcmp(modeBuf, "FireNoMove") == 0) {
                unit->defaultAttackMode = 1;
            } else {
                TFPARSE_ERR_LOC(0x1c5)( reader, "Invalid attack mode : expected FIRE or FIRENOMOVE");
            }
        } else if (strcmp(token, "SetRequirements") == 0) {
            if (!Textfile_ParseRequirements(
                    reader,
                    1,
                    &unit->reqFlag0,
                    unit->reqData1,
                    unit->reqData2,
                    &unit->reqFlag3,
                    &unit->reqFlag4)) {
                return 0;
            }
        } else if (strcmp(token, "SetStrength") == 0) {
            if (!Tfparse_ReadIntegerList(reader, &unit->strength, 1)) {
                GAME_ERROR_AT(0x1d1, "Expected Integer");
                return 0;
            }
        } else if (!g_tacticsPostInitFlag && strcmp(token, "SetSelfHeal") == 0) {
            TFPARSE_ERR_LOC(0x1d5)( reader, "units.txt '%s' command may only be used in expansion pack games.", "SetSelfHeal");
        } else if (g_tacticsPostInitFlag && strcmp(token, "SetSelfHeal") == 0) {
            if (unit->strength == 0) {
                TFPARSE_ERR_LOC(0x1da)( reader, "%s must appear after %s", "SetSelfHeal", "SetStrength");
            }
            if (!Tfparse_ReadIntegerList(reader, vals, 2)) {
                GAME_ERROR_AT(0x1dc, "Expected Integer");
                return 0;
            }
            unit->extFlags |= 1;
            unit->selfHealParam = vals[0];
            unit->selfHealRate = (float)unit->strength / (float)vals[1];
            unit->flags |= 0x01000000;
        } else if (strcmp(token, "SetPhysics") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 2)) {
                GAME_ERROR_AT(0x1e4, "Expected Integer");
                return 0;
            }
            unit->physics0 = (unsigned char)vals[0];
            unit->physics1 = (unsigned char)vals[1];
        } else if (strcmp(token, "SetHitSize") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 1)) {
                GAME_ERROR_AT(0x1ea, "Expected Integer");
                return 0;
            }
            unit->hitSize = (unsigned char)vals[0];
        } else if (strcmp(token, "SetSeeingRange") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 1)) {
                GAME_ERROR_AT(0x1ef, "Expected Integer");
                return 0;
            }
            unit->seeingRange = (unsigned char)vals[0];
        } else if (strcmp(token, "SetVulnerability") == 0) {
            if (!Tfparse_ReadStringList(reader, strPtrs, 2, 64)) {
                GAME_ERROR_AT(0x1f4, "Expected String");
                return 0;
            }
            unit->defenseType = Textfile_FindDefense(strBufs[0]);
            unit->vulnerability = atoi(strBufs[1]);
        } else if (strcmp(token, "SetCarry") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 2)) {
                GAME_ERROR_AT(0x1fa, "Expected Integer");
                return 0;
            }
            unit->carry0 = (unsigned char)vals[0];
            unit->carry1 = (unsigned char)vals[1];
        } else if (strcmp(token, "SetBuildingSrcAndDst") == 0) {
            if (!Tfparse_ExpectOpenBrace(reader)) {
                return 0;
            }
            for (i = 0; i < 20; ++i) {
                char peekBuf[64];
                if (Tfparse_PeekToken(reader, peekBuf, 64)) {
                    if (strcmp(peekBuf, "}") == 0) {
                        break;
                    }
                    unit->buildingSrcDstCount++;
                    if (!Tfparse_ReadStringList(reader, strPtrs, 3, 64)) {
                        GAME_ERROR_AT(0x20a, "Expected String");
                        return 0;
                    }
                    strcpy(unit->buildingSrcDst[i].srcName, strBufs[0]);
                    strcpy(unit->buildingSrcDst[i].dstName, strBufs[1]);
                    unit->buildingSrcDst[i].value = atoi(strBufs[2]);
                }
            }
            if (!Tfparse_ExpectCloseBrace(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetResourceTransport") == 0) {
            if (Tfparse_ReadIntegerList(reader, vals, 4) != 4) {
                TFPARSE_ERR_LOC(0x218)( reader, "Wrong number of parameters");
            }
            int idx = vals[0];
            unit->resourceTransport[idx].val0 = vals[1];
            unit->resourceTransport[idx].val1 = vals[2];
            unit->resourceTransport[idx].val2 = vals[3];
        } else if (strcmp(token, "SetTransportLoadAnimation") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 2)) {
                GAME_ERROR_AT(0x220, "Expected Integer");
                return 0;
            }
            unit->transportLoadAngle = ((unsigned int)(int)((float)vals[0] * kDegToByteAngle) & 0x00ff0000U) >> 16;
            unit->transportLoadParam = vals[1];
        } else if (strcmp(token, "SetIdleAnimation") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 4)) {
                GAME_ERROR_AT(0x226, "Expected Integer");
                return 0;
            }
            unit->flags |= 0x40000000;
            int min0 = (vals[1] < vals[0]) ? vals[1] : vals[0];
            unit->idleAnimMin0 = (min0 > 1) ? min0 : 1;
            int max0 = (vals[1] > vals[0]) ? vals[1] : vals[0];
            unit->idleAnimMax0 = (max0 > 1) ? max0 : 1;
            unit->idleAnimMin1 = (vals[2] < vals[3]) ? vals[2] : vals[3];
            unit->idleAnimMax1 = (vals[2] > vals[3]) ? vals[2] : vals[3];
        } else if (strcmp(token, "SetTransportUnLoadAnimation") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 2)) {
                GAME_ERROR_AT(0x22f, "Expected Integer");
                return 0;
            }
            unit->transportUnloadAngle = ((unsigned int)(int)((float)vals[0] * kDegToByteAngle) & 0x00ff0000U) >> 16;
            unit->transportUnloadParam = vals[1];
        } else if (strcmp(token, "IsHuman") == 0) {
            if (!Tfparse_ExpectOpenParen(reader) || !Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            unit->flags |= 0x00000400;
        } else if (strcmp(token, "IsSequentialFire") == 0) {
            if (!Tfparse_ExpectOpenParen(reader) || !Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            unit->extFlags |= 1;
            unit->flags |= 0x00000800;
        } else if (!g_tacticsPostInitFlag && strcmp(token, "CanPowerSpike") == 0) {
            TFPARSE_ERR_LOC(0x240)( reader, "units.txt '%s' command may only be used in expansion pack games.", "CanPowerSpike");
        } else if (g_tacticsPostInitFlag && strcmp(token, "CanPowerSpike") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 4)) {
                GAME_ERROR_AT(0x243, "Expected Integer");
                return 0;
            }
            unit->extFlags |= 1;
            unit->flags |= 0x00000020;
            unit->powerSpike0 = vals[0];
            unit->powerSpike1 = vals[1];
            unit->powerSpike2 = vals[2];
            unit->powerSpike3 = vals[3];
        } else if (!g_tacticsPostInitFlag && strcmp(token, "CanEMPPulse") == 0) {
            TFPARSE_ERR_LOC(0x24d)( reader, "units.txt '%s' command may only be used in expansion pack games.", "CanEMPPulse");
        } else if (g_tacticsPostInitFlag && strcmp(token, "CanEMPPulse") == 0) {
            unit->extFlags |= 1;
            unit->flags |= 0x00000040;
            if (!Tfparse_ExpectOpenBrace(reader)) {
                return 0;
            }
            while (Tfparse_ReadToken(reader, subToken, 64)) {
                if (strcmp(subToken, "}") == 0) {
                    break;
                } else if (strcmp(subToken, "SetAnimSection") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->empAnimSection, 1)) {
                        GAME_ERROR_AT(0x25d, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetBlastDelay") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->empBlastDelay, 1)) {
                        GAME_ERROR_AT(0x260, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetDisableTime") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->empDisableTime, 1)) {
                        GAME_ERROR_AT(0x263, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetRefireDelay") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->empRefireDelay, 1)) {
                        GAME_ERROR_AT(0x266, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetRange") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->empRange, 1)) {
                        GAME_ERROR_AT(0x269, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetSound") == 0) {
                    if (!Tfparse_ReadString(reader, strPtrs[0], 64)) {
                        GAME_ERROR_AT(0x26c, "Expected String");
                        return 0;
                    }
                    Sound_CreateEffect(&unit->empSound, strBufs[0], 0x50);
                } else if (strcmp(subToken, "SetExplosion") == 0) {
                    if (!Tfparse_ReadString(reader, strPtrs[0], 64)) {
                        GAME_ERROR_AT(0x270, "Expected String");
                        return 0;
                    }
                    unit->empExplosion = ExplosionType_Find(strBufs[0]);
                    if (unit->empExplosion == 0) {
                        GAME_REPORT_LOC(0x273)( 1, "Explosion type \"%s\" not previously defined\n", strBufs[0]);
                        return 0;
                    }
                } else {
                    GAME_REPORT_LOC(0x278)( 1, "Unknown string in emppulse information %s", subToken);
                    provisional_Tfparse_04a2b0(reader);
                    return 0;
                }
            }
            unit->empRefireDelay += unit->empBlastDelay + unit->empDisableTime;
        } else if (!g_tacticsPostInitFlag && strcmp(token, "CanTerraform") == 0) {
            TFPARSE_ERR_LOC(0x28c)( reader, "units.txt '%s' command may only be used in expansion pack games.", "CanTerraform");
        } else if (g_tacticsPostInitFlag && strcmp(token, "CanTerraform") == 0) {
            unit->extFlags |= 1;
            unit->flags |= 0x00800000;
            if (!Tfparse_ExpectOpenBrace(reader)) {
                return 0;
            }
            while (Tfparse_ReadToken(reader, subToken, 64)) {
                if (strcmp(subToken, "}") == 0) {
                    break;
                } else if (strcmp(subToken, "SetAnimSection") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->terraformAnimSection, 1)) {
                        GAME_ERROR_AT(0x29c, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetRadius") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->terraformRadius, 1)) {
                        GAME_ERROR_AT(0x29f, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetTile") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->terraformTile, 1)) {
                        GAME_ERROR_AT(0x2a2, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetSound") == 0) {
                    if (!Tfparse_ReadString(reader, strPtrs[0], 64)) {
                        GAME_ERROR_AT(0x2a5, "Expected String");
                        return 0;
                    }
                    Sound_CreateEffect(&unit->terraformSound, strBufs[0], 0x50);
                } else if (strcmp(subToken, "SetExplosion") == 0) {
                    if (!Tfparse_ReadString(reader, strPtrs[0], 64)) {
                        GAME_ERROR_AT(0x2a9, "Expected String");
                        return 0;
                    }
                    unit->terraformExplosion = ExplosionType_Find(strBufs[0]);
                    if (unit->terraformExplosion == 0) {
                        GAME_REPORT_LOC(0x2ac)( 1, "Explosion type \"%s\" not previously defined\n", strBufs[0]);
                        return 0;
                    }
                } else {
                    GAME_REPORT_LOC(0x2b1)( 1, "Unknown string in terraform information %s", subToken);
                    provisional_Tfparse_04a2b0(reader);
                    return 0;
                }
            }
        } else if (strcmp(token, "NoEdit") == 0) {
            if (!Tfparse_ExpectOpenParen(reader) || !Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            unit->flags |= 0x80000000U;
        } else if (strcmp(token, "IsDecoyOf") == 0) {
            if (!Tfparse_ReadStringList(reader, strPtrs, 2, 64)) {
                GAME_ERROR_AT(0x2c1, "Expected String");
                return 0;
            }
            strcpy(unit->decoyName, strBufs[0]);
            unit->isDecoy = 1;
            unit->decoyValue = atoi(strBufs[1]);
        } else if (strcmp(token, "CanBlend") == 0) {
            if (!Tfparse_ExpectOpenParen(reader) || !Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            unit->flags |= 0x00004000;
        } else if (strcmp(token, "CanGrab") == 0) {
            if (!Tfparse_ReadStringList(reader, strPtrs, 2, 64)) {
                GAME_ERROR_AT(0x2cf, "Expected String");
                return 0;
            }
            unit->flags |= 0x00000001;
            strcpy(unit->grabName, strBufs[0]);
            unit->grabValue = atoi(strBufs[1]);
        } else if (strcmp(token, "CanSpy") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 3)) {
                GAME_ERROR_AT(0x2d6, "Expected Integer");
                return 0;
            }
            unit->flags |= 0x00000010;
            unit->spy[0] = vals[0];
            unit->spy[1] = vals[1];
            unit->spy[2] = vals[2];
        } else if (strcmp(token, "CanSabotage") == 0) {
            if (!Tfparse_ReadIntegerList(reader, vals, 3)) {
                GAME_ERROR_AT(0x2de, "Expected Integer");
                return 0;
            }
            unit->flags |= 0x00000080;
            unit->sabotage[0] = vals[0];
            unit->sabotage[1] = vals[1];
            unit->sabotage[2] = vals[2];
        } else if (strcmp(token, "CanBoomerang") == 0) {
            if (!Tfparse_ExpectOpenParen(reader) || !Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            unit->flags |= 0x00001000;
        } else if (strcmp(token, "CanBoost") == 0) {
            if (!Tfparse_ExpectOpenParen(reader) || !Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            unit->flags |= 0x00000200;
        } else if (strcmp(token, "CanAlternate") == 0) {
            if (!Tfparse_ReadStringList(reader, strPtrs, 2, 64)) {
                GAME_ERROR_AT(0x2f1, "Expected String");
                return 0;
            }
            unit->flags |= 0x00002000;
            strcpy(unit->alternateName, strBufs[0]);
            unit->alternateValue = atoi(strBufs[1]);
        } else if (strcmp(token, "CanVeteran") == 0) {
            if (!Tfparse_ReadStringList(reader, strPtrs, 3, 64)) {
                GAME_ERROR_AT(0x2f8, "Expected String");
                return 0;
            }
            unit->flags |= 0x00008000;
            strcpy(unit->veteranName, strBufs[0]);
            unit->veteranValue1 = atoi(strBufs[1]);
            unit->veteranValue2 = atoi(strBufs[2]);
        } else if (strcmp(token, "CanPhase") == 0) {
            if (!Tfparse_ReadStringList(reader, strPtrs, 4, 64)) {
                GAME_ERROR_AT(0x300, "Expected String");
                return 0;
            }
            unit->flags |= 0x20000000;
            unit->phase0 = atoi(strBufs[0]);
            unit->phase1 = atoi(strBufs[1]);
            strcpy(unit->phaseName, strBufs[2]);
            unit->phase3 = atoi(strBufs[3]);
        } else if (strcmp(token, "CanMorphIntoOverlay") == 0) {
            if (!Tfparse_ReadStringList(reader, strPtrs, 2, 64)) {
                GAME_ERROR_AT(0x309, "Expected String");
                return 0;
            }
            unit->flags |= 0x00000002;
            unit->morphOverlayExplosion = ExplosionType_Find(strBufs[0]);
            unit->morphOverlayValue = atoi(strBufs[1]);
        } else if (strcmp(token, "CanMorphIntoUnit") == 0) {
            if (!Tfparse_ReadStringList(reader, strPtrs, 2, 64)) {
                GAME_ERROR_AT(0x30f, "Expected String");
                return 0;
            }
            unit->flags |= 0x00000004;
            unit->morphUnitExplosion = ExplosionType_Find(strBufs[0]);
            unit->morphUnitValue = atoi(strBufs[1]);
        } else if (strcmp(token, "CanBeMorphedInto") == 0) {
            if (!Tfparse_ExpectOpenParen(reader) || !Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            unit->flags |= 0x00000008;
        } else if (strcmp(token, "ChargeWeapon") == 0) {
            unit->flags |= 0x00400000;
            if (!Tfparse_ReadIntegerList(reader, &unit->chargeWeaponTime, 1)) {
                GAME_ERROR_AT(0x31a, "Expected Integer");
                return 0;
            }
            unit->chargeWeaponTime *= 100;
        } else if (strcmp(token, "NoAutoTarget") == 0) {
            if (!Tfparse_ExpectOpenParen(reader) || !Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            unit->flags |= 0x10000000;
        } else if (strcmp(token, "SetRundownInfo") == 0) {
            if (!Tfparse_ExpectOpenBrace(reader)) {
                return 0;
            }
            while (Tfparse_ReadToken(reader, subToken, 64)) {
                if (strcmp(subToken, "}") == 0) {
                    break;
                } else if (strcmp(subToken, "SetAttack") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->rundownAttack, 1)) {
                        GAME_ERROR_AT(0x32d, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetDefence") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->rundownDefence, 1)) {
                        GAME_ERROR_AT(0x330, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "SetSquishSound") == 0) {
                    if (!Tfparse_ReadString(reader, strPtrs[0], 64)) {
                        GAME_ERROR_AT(0x333, "Expected String");
                        return 0;
                    }
                    Sound_CreateEffect(&unit->rundownSquishSound, strBufs[0], 0x50);
                } else {
                    GAME_REPORT_LOC(0x337)( 1, "Unknown string in rundown information %s", subToken);
                    provisional_Tfparse_04a2b0(reader);
                    return 0;
                }
            }
        } else if (!g_tacticsPostInitFlag && strcmp(token, "SetTactAI") == 0) {
            TFPARSE_ERR_LOC(0x340)( reader, "units.txt '%s' command may only be used in expansion pack games.", "SetTactAI");
        } else if (g_tacticsPostInitFlag && strcmp(token, "SetTactAI") == 0) {
            unit->extFlags |= 1;
            if (!Tfparse_ReadIntegerList(reader, vals, 3)) {
                GAME_ERROR_AT(0x344, "Expected Integer");
                return 0;
            }
            unit->tactAI0 = vals[0];
            unit->tactAI1 = (vals[1] == -1) ? -1 : (2 - vals[1]);
            unit->tactAI2 = vals[2];
        } else if (!g_tacticsPostInitFlag && strcmp(token, "SetGroup") == 0) {
            TFPARSE_ERR_LOC(0x34c)( reader, "units.txt '%s' command may only be used in expansion pack games.", "SetGroup");
        } else if (g_tacticsPostInitFlag && strcmp(token, "SetGroup") == 0) {
            unit->extFlags |= 1;
            if (!Tfparse_ExpectOpenBrace(reader)) {
                return 0;
            }
            while (Tfparse_ReadToken(reader, subToken, 64)) {
                if (strcmp(subToken, "}") == 0) {
                    break;
                } else if (strcmp(subToken, "ProcessEvery") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->processEvery, 1)) {
                        GAME_ERROR_AT(0x35b, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "MaskGiven") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->maskGiven, 1)) {
                        GAME_ERROR_AT(0x35e, "Expected Integer");
                        return 0;
                    }
                    if (unit->maskGiven != 0) {
                        unit->flags |= 0x00020000;
                    }
                } else if (strcmp(subToken, "RadiusGiven") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->radiusGiven, 1)) {
                        GAME_ERROR_AT(0x363, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "LOSMaskRequired") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->losMaskRequired, 1)) {
                        GAME_ERROR_AT(0x366, "Expected Integer");
                        return 0;
                    }
                    if (unit->losMaskRequired != 0) {
                        unit->flags |= 0x00040000;
                    }
                } else if (strcmp(subToken, "LOSMaskRequiredAlly") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->losMaskRequiredAlly, 1)) {
                        GAME_ERROR_AT(0x36b, "Expected Integer");
                        return 0;
                    }
                    if (unit->losMaskRequiredAlly != 0) {
                        unit->flags |= 0x00040000;
                    }
                } else if (strcmp(subToken, "LOSMaskLasts") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->losMaskLasts, 1)) {
                        GAME_ERROR_AT(0x370, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "ControlMaskRequired") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->controlMaskRequired, 1)) {
                        GAME_ERROR_AT(0x373, "Expected Integer");
                        return 0;
                    }
                    if (unit->controlMaskRequired != 0) {
                        unit->flags |= 0x00080000;
                    }
                } else if (strcmp(subToken, "ControlMaskRequiredAlly") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->controlMaskRequiredAlly, 1)) {
                        GAME_ERROR_AT(0x378, "Expected Integer");
                        return 0;
                    }
                    if (unit->controlMaskRequiredAlly != 0) {
                        unit->flags |= 0x00080000;
                    }
                } else if (strcmp(subToken, "ControlMaskTakenByAlly") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->controlMaskTakenByAlly, 1)) {
                        GAME_ERROR_AT(0x37d, "Expected Integer");
                        return 0;
                    }
                    if (unit->controlMaskTakenByAlly != 0) {
                        unit->flags |= 0x00100000;
                    }
                } else if (strcmp(subToken, "ControlMaskTakenByNeutral") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->controlMaskTakenByNeutral, 1)) {
                        GAME_ERROR_AT(0x382, "Expected Integer");
                        return 0;
                    }
                    if (unit->controlMaskTakenByNeutral != 0) {
                        unit->flags |= 0x00100000;
                    }
                } else if (strcmp(subToken, "ControlMaskTakenByEnemy") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->controlMaskTakenByEnemy, 1)) {
                        GAME_ERROR_AT(0x387, "Expected Integer");
                        return 0;
                    }
                    if (unit->controlMaskTakenByEnemy != 0) {
                        unit->flags |= 0x00100000;
                    }
                } else if (strcmp(subToken, "ControlMaskLasts") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->controlMaskLasts, 1)) {
                        GAME_ERROR_AT(0x38c, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "RetrainingTime") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->retrainingTime, 1)) {
                        GAME_ERROR_AT(0x38f, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "UncontrolledProvokedBehaviour") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->uncontrolledProvokedBehaviour, 1)) {
                        GAME_ERROR_AT(0x397, "Expected Integer");
                        return 0;
                    }
                    unit->flags |= 0x00200000;
                } else if (strcmp(subToken, "UncontrolledProvokedRadius") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, &unit->uncontrolledProvokedRadius, 1)) {
                        GAME_ERROR_AT(0x39b, "Expected Integer");
                        return 0;
                    }
                } else if (strcmp(subToken, "Wander") == 0) {
                    if (!Tfparse_ReadIntegerList(reader, vals, 5)) {
                        GAME_ERROR_AT(0x39e, "Expected Integer");
                        return 0;
                    }
                    unit->wander[0] = vals[0];
                    unit->wander[1] = vals[1];
                    unit->wander[2] = vals[2];
                    unit->wander[3] = vals[3];
                    unit->wander[4] = vals[4];
                } else {
                    GAME_REPORT_LOC(0x3a6)( 1, "Unknown string in group information %s", subToken);
                    provisional_Tfparse_04a2b0(reader);
                    return 0;
                }
            }
        } else if (strcmp(token, "AddPart") == 0) {
            if (unit->partCount >= 3) {
                GAME_REPORT_LOC(0x3b1)( 1, "Too many parts in unit %d", unit->description);
                provisional_Tfparse_04a2b0(reader);
                return 0;
            }
            PartType *part = provisional_sub_93f10(reader, unit);
            unit->parts[unit->partCount] = part;
            if (part == 0) {
                return 0;
            }
            unit->partCount++;
        } else {
            GAME_REPORT_LOC(0x3bc)( 1, "Unknown String in Unit Definition : '%s'", token);
            provisional_Tfparse_04a2b0(reader);
            return 0;
        }
    }

    int res = UnitType_Validate(unit);
    if (res != 0 && defaultUnit > 0) {
        StartList_AddEntry((int)unit->side, unit, defaultUnit);
    }
    Mp_RegisterUnitEquivalents(unit, equivNames, equivCount);
    return res;
}

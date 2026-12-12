#include <string.h>

#include "game_report.h"
#include "tfparse.h"

struct TextReader {
    unsigned char pad_00[0x118];
    unsigned char atEnd;
};

struct TileEffectCell {
    unsigned char type;
    unsigned char data;
};

struct TileEffectMap {
    const char *spriteName;
    short width;
    short pad_06;
    TileEffectCell *grid;
};

struct ActiveUnitSlot {
    int x;
    int y;
    void *unitType;
};

struct BuildingType {
    unsigned unknown00;
    void *buildEffects;                 // +0x04 i386, +0x08 arm64
    TileEffectMap *effects;             // +0x08 i386, +0x10 arm64
    char normalImage[13];               // +0x0c i386, +0x18 arm64
    char iconImage[13];                 // +0x19
    char shadowImage[13];               // +0x26
    char mapImage[13];                  // +0x33
    void *normalSprite;                 // +0x40
    void *iconSprite;                   // +0x44
    void *shadowSprite;                 // +0x48
    void *mapSprite;                    // +0x4c
    int sellActionIndicator;            // +0x50
    int repairActionIndicator;          // +0x54
    int powerUpActionIndicator;         // +0x58
    int powerDownActionIndicator;       // +0x5c
    int packActionIndicator;            // +0x60
    void *currentSprite;                // +0x64
    int constructAnimation;             // +0x68
    int idleAnimation;                  // +0x6c
    int destructAnimation;              // +0x70
    int upgradeAnimation;               // +0x74
    int repairAnimation;                // +0x78
    int rearmAnimation;                 // +0x7c
    int resourceSaleAnimation;          // +0x80
    int boardAnimation;                 // +0x84
    char name[64];                      // +0x88
    char description[64];               // +0xc8
    ActiveUnitSlot activeUnits[4];      // +0x108 (arm64: 304)
    void *associatedUnit;               // +0x138 (arm64: 368)
    short vulnerabilityType;            // +0x13c (arm64: 376)
    short vulnerabilityValue;           // +0x13e
    int cpuLoad;                        // +0x140
    int cpuGainPercent;                 // +0x144
    int cost;                           // +0x148
    int buildTime;                      // +0x14c
    int sellRefund;                     // +0x150
    int sellTime;                       // +0x154
    int stealTime;                      // +0x158
    int packTime;                       // +0x15c
    int unpackTime;                     // +0x160
    void *transportType;                // +0x164 (arm64: 416)
    int offTime;                        // +0x168 (arm64: 424)
    int onTime;                         // +0x16c
    int teleportRange;                  // +0x170
    int hitpointsArg2;                  // +0x174
    int hitpointsArg1;                  // +0x178
    int repairCostB;                    // +0x17c
    int repairCostA;                    // +0x180
    unsigned char pad_184[0x0c];        // +0x184 (arm64: 452)
    unsigned char resourceBlock[0x94];  // +0x190 (5 x 0x20-stride slots; sale@+0, min@+4, need@+8)
    unsigned int sideAndTiles;          // +0x224 (arm64: 612)
    unsigned int spriteAndRadar;        // +0x228
    unsigned int bayAndSeeingHeight;    // +0x22c
    unsigned char pad_230[0x04];        // +0x230
    unsigned char seeingRange;          // +0x234
    unsigned char pad_235;              // +0x235
    short req_236;                      // +0x236
    short req_238;                      // +0x238
    short req_23a[8];                   // +0x23a
    short req_24a;                      // +0x24a
    short req_24c[20];                  // +0x24c
    unsigned char roomsA;               // +0x274
    unsigned char roomsB;               // +0x275
    unsigned char pad_276[0x06];        // +0x276
    unsigned int flags;                 // +0x27c (arm64: 700)
    int forbiddenRange;                 // +0x280 (arm64: 704)
    unsigned char pad_284[0x10];        // +0x284..+0x293 (arm64: 708..723)
    void *decoy;                        // +0x294 (arm64: 728)
    void *original;                     // +0x298 (arm64: 736)
    void *upgradesFrom;                 // +0x29c (arm64: 744)
    void *upgrade;                      // +0x2a0 (arm64: 752)
    void *healthExplosions;             // +0x2a4 (arm64: 760)
    unsigned char deathSfx[0x10];       // +0x2a8 (arm64: 768)
    void *teleportExplosion;            // +0x2b8 (arm64: 784)
    void *msgConstruct;                 // +0x2bc (arm64: 792)
    void *msgCharged;                   // +0x2c0 (arm64: 800)
    int interfaceA;                     // +0x2c4 (arm64: 808)
    int interfaceB;                     // +0x2c8 (arm64: 812)
};

#define TFBUILD_SOURCE_PATH "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c"

extern "C" {
extern const char *g_errorFile;
extern int g_errorLine;
void __cdecl Game_Error(int category, const char *format, ...);

// Existing claimed/bound callees
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int maxLen);
unsigned __fastcall Tfparse_ReadInteger(TextReader *reader, int *outValue);
unsigned __fastcall Tfparse_ReadIntegerPair(TextReader *reader, int *outFirst, int *outSecond);
unsigned __fastcall Tfparse_ReadIntegerTriple(TextReader *reader, int *outFirst, int *outSecond, int *outThird);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int maxLen);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
void __fastcall Tfparse_NormalizeLeadingSpace(char *text);

void __fastcall String_CopyBounded(char *dst, const char *src, int maxLen);
void *__fastcall Textfile_LoadSprite(const char *name);
int __fastcall Sprite_GetWidth(void *sprite);
int __fastcall Sprite_GetHeight(void *sprite);
int __fastcall OverlayType_FindIndex(const char *name);

unsigned __fastcall Textfile_ParseRequirements(
    TextReader *reader, int keywordRead,
    short *arg3, short *arg4, short *arg5, short *arg6, short *arg7);
unsigned __fastcall Textfile_ParseVulnerability(
    TextReader *reader, int keywordRead, int *outType, int *outValue);
unsigned __fastcall Textfile_ParseCanRepair(TextReader *reader, int keywordRead, int *outFlag);
unsigned __fastcall Textfile_ParseCanHeal(TextReader *reader, int keywordRead, int *outFlag);

unsigned __fastcall Textfile_ParseImageSortHeight(TextReader *reader, int keywordRead, int *outValue);
unsigned __fastcall Textfile_ParseHitpoints(TextReader *reader, int keywordRead, int *outFirst, int *outSecond);
void __fastcall Sound_CreateEffect(void *dst, const char *name, int maxLen);
void __fastcall provisional_sub_40dd0(const char *src, char *dst, int maxLen, int flags);
void *__fastcall provisional_sub_5c080(TextReader *reader, char *token, int maxLen);
void *__fastcall provisional_sub_638b0(const char *name);

unsigned __fastcall Tfbuild_ReadTransportUnit(BuildingType *building, TextReader *reader, int keywordRead);
unsigned __fastcall Tfbuild_ReadDecoy(BuildingType *building, TextReader *reader, int keywordRead);
unsigned __fastcall provisional_ReadIsUpgradeOf(BuildingType *building, TextReader *reader, int keywordRead);
unsigned __fastcall Tfbuild_ReadResource(BuildingType *building, TextReader *reader, int keywordRead);
unsigned __fastcall provisional_ReadSupplyResource(BuildingType *building, TextReader *reader, int keywordRead);
unsigned __fastcall provisional_ReadSetHealthExplosion(BuildingType *building, TextReader *reader, int keywordRead);
unsigned __fastcall Tfbuild_ReadAssociatedUnit(BuildingType *building, TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall provisional_ReadBuildingImages(BuildingType *building, TextReader *reader, int keywordRead);

// Unbound callees (verified from decoded retail PE; documented for parent binding adoption)
unsigned __fastcall Textfile_ParseSide(TextReader *reader, int keywordRead, int *outSide);
unsigned __fastcall Textfile_ParseDescription(TextReader *reader, int keywordRead, char *outBuf, int maxLen);
unsigned __fastcall Textfile_ParseCPULoad(TextReader *reader, int keywordRead, int *outCpuLoad);
unsigned __fastcall Textfile_ParseCost(TextReader *reader, int keywordRead, int *outCost, int *outTime);
unsigned __fastcall Tfbuild_ParseSpyType(BuildingType *building, TextReader *reader, int keywordRead);
unsigned __fastcall Tfbuild_ReadActivePart(BuildingType *building, TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfmap_ParseEfficiencyHitPoints(BuildingType *building, TextReader *reader, int keywordRead);
unsigned __fastcall Tfmap_ParseEfficiencyResource(BuildingType *building, TextReader *reader, int keywordRead);
unsigned __fastcall Tfbuild_ReadGroup(TextReader *reader, int keywordRead, BuildingType *building);
void __fastcall Mp_SetDefinitionNames(BuildingType *building, char equivalents[][64], int count);
void __fastcall Build_FreeTypeDefinition(BuildingType *building);
void __fastcall Build_InitBuildingType(BuildingType *building);
BuildingType *__fastcall Build_CreateBuildingType(void);
BuildingType *__fastcall Building_FindDefinitionByName(const char *name);
}

inline int readSpriteSection(TextReader *reader, int *outSection) {
    char token[64];
    int value;
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &value)) {
        Tfparse_ReportExpected(reader, "SpriteSection", token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    *outSection = value;
    return 1;
}

inline int readActionIndicator(TextReader *reader, int *outIndex) {
    char token[64];
    int index;
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, token, 64)) {
        Tfparse_ReportExpected(reader, "", token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    index = OverlayType_FindIndex(token);
    if (index == -1) {
        Tfparse_ReportExpected(reader, "", "OverlayType");
        return 0;
    }
    *outIndex = index;
    return 1;
}

inline int readFlagKeyword(TextReader *reader, unsigned int *flags, unsigned int mask) {
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    *flags |= mask;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

inline int readMsgKeyword(TextReader *reader, void **outMsg) {
    char token[64];
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, token, 64)) {
        Tfparse_ReportExpected(reader, "", token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    *outMsg = provisional_sub_638b0(token);
    return 1;
}

inline int signExtend4(unsigned int bits) {
    int v = (int)(bits & 0x0f);
    return (v & 0x08) ? (v | ~0x0f) : v;
}

extern "C" unsigned __fastcall Tfbuild_DefineBuildingType(TextReader *reader, int keywordRead) {
    char token[64];
    char name[64];
    char equivalents[6][64];
    int equivCount = 0;
    BuildingType *building;
    int i;

    if (!keywordRead) {
        if (!Tfparse_ExpectToken(reader, "DefineBuildingType", token)) {
            if (!reader->atEnd) {
                Tfparse_ReportExpected(reader, "DefineBuildingType", token);
            }
            return 0;
        }
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, name, 64)) {
        Tfparse_ReportExpected(reader, "", name);
        return 0;
    }

    building = Building_FindDefinitionByName(name);
    if (building != 0) {
        g_reportFile = TFBUILD_SOURCE_PATH;
        g_reportLine = 1924;
        Game_Report(4, "Redefining building [%s]", name);
        Build_FreeTypeDefinition(building);
        Build_InitBuildingType(building);
    } else {
        building = Build_CreateBuildingType();
        if (building == 0) {
            return 0;
        }
    }

    String_CopyBounded(building->name, name, 64);

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    if (!Tfparse_ExpectOpenBrace(reader)) {
        return 0;
    }

    while (Tfparse_ReadToken(reader, token, 64)) {
        if (strcmp(token, "}") == 0) {
            Tfparse_NormalizeLeadingSpace(building->description);
            _strupr(building->normalImage);
            _strupr(building->iconImage);

            if (strcmp(building->normalImage, "NONE") == 0) {
                g_errorFile = TFBUILD_SOURCE_PATH;
                g_errorLine = 1960;
                Game_Error(4, "Missing image definitions for building [%s]", building->description);
            }

            building->iconSprite = Textfile_LoadSprite(building->iconImage);
            if (building->iconSprite == 0) {
                return 0;
            }
            {
                int w = Sprite_GetWidth(building->iconSprite);
                int h = Sprite_GetHeight(building->iconSprite);
                building->spriteAndRadar =
                    (building->spriteAndRadar & ~0x00000fffu) | ((unsigned int)w & 0x0fffu);
                building->spriteAndRadar =
                    (building->spriteAndRadar & ~0x00fff000u) | (((unsigned int)h & 0x0fffu) << 12);
            }

            building->normalSprite = Textfile_LoadSprite(building->normalImage);
            if (building->normalSprite == 0) {
                return 0;
            }
            {
                int w = Sprite_GetWidth(building->normalSprite);
                int h = Sprite_GetHeight(building->normalSprite);
                int tileW = w / 24;
                int tileH = h / 24;
                building->spriteAndRadar =
                    (building->spriteAndRadar & ~0x00000fffu) | ((unsigned int)w & 0x0fffu);
                building->spriteAndRadar =
                    (building->spriteAndRadar & ~0x00fff000u) | (((unsigned int)h & 0x0fffu) << 12);
                building->sideAndTiles =
                    (building->sideAndTiles & ~0x000f0000u) | (((unsigned int)tileW & 0x0fu) << 16);
                building->sideAndTiles =
                    (building->sideAndTiles & ~0x00f00000u) | (((unsigned int)tileH & 0x0fu) << 20);
            }

            building->mapSprite = Textfile_LoadSprite(building->mapImage);
            if (building->mapSprite == 0) {
                return 0;
            }

            for (i = 0; i < 4; ++i) {
                if (building->activeUnits[i].unitType != 0) {
                    int tx = building->activeUnits[i].x / 24;
                    int ty = building->activeUnits[i].y / 24;
                    int tileW = signExtend4(building->sideAndTiles >> 16);
                    int tileH = signExtend4(building->sideAndTiles >> 20);
                    if (tx < 0 || tx >= tileW || ty < 0 || ty >= tileH ||
                        building->effects->grid[ty * building->effects->width + tx].type == 0x1f) {
                        g_reportFile = TFBUILD_SOURCE_PATH;
                        g_reportLine = 2025;
                        Game_Report(
                            1,
                            "Building '%s' active unit %d is not positioned on a tile effect",
                            building->name,
                            i);
                    }
                }
            }

            Sprite_GetWidth(building->mapSprite);
            Sprite_GetHeight(building->mapSprite);

            building->shadowSprite = 0;
            if (building->shadowImage[0] != '\0') {
                building->shadowSprite = Textfile_LoadSprite(building->shadowImage);
                if (building->shadowSprite == 0) {
                    return 0;
                }
            }

            if ((building->flags & 0x40u) != 0 && (building->bayAndSeeingHeight & 0x0fu) != 0x0fu) {
                int bayX = signExtend4(building->bayAndSeeingHeight);
                int bayY = signExtend4(building->bayAndSeeingHeight >> 4);
                building->effects->grid[bayY * building->effects->width + bayX].type = 5;
            }

            Mp_SetDefinitionNames(building, equivalents, equivCount);
            building->currentSprite = building->iconSprite;
            return 1;
        }

        if (strcmp(token, "SetBuildingImages") == 0) {
            if (!provisional_ReadBuildingImages(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "SetShadowImage") == 0) {
            char buf[64];
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadStringToken(reader, buf, 64)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            String_CopyBounded(building->shadowImage, buf, 13);
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetDescription") == 0) {
            char buf[64];
            if (!Textfile_ParseDescription(reader, 1, buf, 64)) {
                return 0;
            }
            provisional_sub_40dd0(buf, building->description, 64, 1);
        } else if (strcmp(token, "IsDecoyOf") == 0) {
            if (!Tfbuild_ReadDecoy(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "SetMsgConstruct") == 0) {
            if (!readMsgKeyword(reader, &building->msgConstruct)) {
                return 0;
            }
        } else if (strcmp(token, "SetMsgCharged") == 0) {
            if (!readMsgKeyword(reader, &building->msgCharged)) {
                return 0;
            }
        } else if (strcmp(token, "IsUpgradeOf") == 0) {
            if (!provisional_ReadIsUpgradeOf(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "SetSell") == 0) {
            int refund = 0;
            int time = 0;
            if (!Tfparse_ReadIntegerPair(reader, &refund, &time)) {
                return 0;
            }
            building->sellRefund = (refund < 0) ? -1 : refund;
            building->sellTime = (time < 0) ? 1 : time;
        } else if (strcmp(token, "SetResource") == 0) {
            if (!Tfbuild_ReadResource(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "SetResourceSale") == 0) {
            int idx = 0;
            int amt = 0;
            int minAmt = 0;
            if (!Tfparse_ReadIntegerTriple(reader, &idx, &amt, &minAmt)) {
                return 0;
            }
            if (idx >= 0 && idx < 5 && amt > 0 && minAmt >= 0) {
                int *slot = (int *)(building->resourceBlock + idx * 0x20);
                slot[0] = amt;
                slot[1] = minAmt;
            } else {
                g_reportFile = TFBUILD_SOURCE_PATH;
                g_reportLine = 444;
                Game_Report(
                    1,
                    "SetResourceSale for [%s] - invalid value [%d %d %d]",
                    building->description,
                    idx,
                    amt,
                    minAmt);
                return 0;
            }
        } else if (strcmp(token, "SupplyResource") == 0) {
            if (!provisional_ReadSupplyResource(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "NeedResource") == 0) {
            int idx = 0;
            int amt = 0;
            if (!Tfparse_ReadIntegerPair(reader, &idx, &amt)) {
                return 0;
            }
            if (idx >= 0 && idx < 5 && amt > 0) {
                int *slot = (int *)(building->resourceBlock + idx * 0x20);
                slot[2] = amt;
            } else {
                g_reportFile = TFBUILD_SOURCE_PATH;
                g_reportLine = 519;
                Game_Report(
                    1,
                    "NeedResource for [%s] - invalid value [%d %d]",
                    building->description,
                    idx,
                    amt);
                return 0;
            }
        } else if (strcmp(token, "SetOffOnTimes") == 0) {
            int offTime = 0;
            int onTime = 0;
            if (!Tfparse_ReadIntegerPair(reader, &offTime, &onTime)) {
                return 0;
            }
            building->offTime = (offTime > 0) ? offTime : 0;
            building->onTime = (onTime > 0) ? onTime : 0;
        } else if (strcmp(token, "SetCPULoad") == 0) {
            if (!Textfile_ParseCPULoad(reader, 1, &building->cpuLoad)) {
                return 0;
            }
        } else if (strcmp(token, "SetCPUGainPercent") == 0) {
            char buf[64];
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &building->cpuGainPercent)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetStealTime") == 0) {
            char buf[64];
            int stealTime = 0;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &stealTime)) {
                return 0;
            }
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            building->stealTime = (stealTime > 0) ? stealTime : 0;
        } else if (strcmp(token, "SetRadar") == 0) {
            char buf[64];
            int radarA = 0;
            int radarB = 0;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &radarA)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &radarB)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            building->spriteAndRadar =
                (building->spriteAndRadar & ~0x0f000000u) | (((unsigned int)radarA & 0x0fu) << 24);
            building->spriteAndRadar =
                (building->spriteAndRadar & ~0xf0000000u) | (((unsigned int)radarB & 0x0fu) << 28);
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetSeeingRange") == 0) {
            char buf[64];
            int range = 0;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &range)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            if (range >= 20) {
                range = 20;
            }
            if (range <= 0) {
                range = 0;
            }
            building->seeingRange = (unsigned char)range;
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetSeeingHeight") == 0) {
            char buf[64];
            int height = 0;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &height)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            building->bayAndSeeingHeight =
                (building->bayAndSeeingHeight & ~0x00000f00u) | (((unsigned int)height & 0x0fu) << 8);
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetBay") == 0) {
            char buf[64];
            int bayX = 0;
            int bayY = 0;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &bayX)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &bayY)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            building->bayAndSeeingHeight =
                (building->bayAndSeeingHeight & ~0x0000000fu) | ((unsigned int)bayX & 0x0fu);
            building->bayAndSeeingHeight =
                (building->bayAndSeeingHeight & ~0x000000f0u) | (((unsigned int)bayY & 0x0fu) << 4);
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetRooms") == 0) {
            char buf[64];
            int roomsA = 0;
            int roomsB = 0;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &roomsA)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &roomsB)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            building->roomsA = (unsigned char)roomsA;
            building->roomsB = (unsigned char)roomsB;
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetRequirements") == 0) {
            if (!Textfile_ParseRequirements(
                    reader,
                    1,
                    &building->req_238,
                    building->req_23a,
                    building->req_24c,
                    &building->req_236,
                    &building->req_24a)) {
                return 0;
            }
        } else if (strcmp(token, "SetGroup") == 0) {
            building->flags |= 0x4000u;
            if (!Tfbuild_ReadGroup(reader, 1, building)) {
                return 0;
            }
        } else if (strcmp(token, "SetHitpoints") == 0) {
            if (!Textfile_ParseHitpoints(reader, 1, &building->hitpointsArg1, &building->hitpointsArg2)) {
                return 0;
            }
        } else if (strcmp(token, "SetImageSortHeight") == 0) {
            int sortHeight = 0;
            if (!Textfile_ParseImageSortHeight(reader, 1, &sortHeight)) {
                return 0;
            }
        } else if (strcmp(token, "SetSide") == 0) {
            int side = 0;
            if (!Textfile_ParseSide(reader, 1, &side)) {
                return 0;
            }
            building->sideAndTiles =
                (building->sideAndTiles & ~0x0000ff00u) | (((unsigned int)side & 0xffu) << 8);
        } else if (strcmp(token, "SetEquivalentBuilding") == 0) {
            char eqName[64];
            char keywordBuf[64];
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadStringToken(reader, eqName, 64)) {
                // Mirrors inlined Tfbuild_ReadEquivalentBuilding (src/tfbuild_equivalent.cpp):
                // passes the local keyword buffer rather than eqName on string token failure.
                Tfparse_ReportExpected(reader, "", keywordBuf);
                return 0;
            }
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            if (equivCount >= 6) {
                g_reportFile = TFBUILD_SOURCE_PATH;
                g_reportLine = 2287;
                Game_Report(1, "Too many equivalents for a building");
                return 0;
            }
            strcpy(equivalents[equivCount], eqName);
            ++equivCount;
        } else if (strcmp(token, "SetCost") == 0) {
            if (!Textfile_ParseCost(reader, 1, &building->cost, &building->buildTime)) {
                return 0;
            }
        } else if (strcmp(token, "SetRepairCost") == 0) {
            char buf[64];
            int costA = 0;
            int costB = 0;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &costA) || costA < 0) {
                Tfparse_ReportExpected(reader, "SetRepairCost", buf);
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &costB) || costB < 0) {
                Tfparse_ReportExpected(reader, "SetRepairCost", buf);
                return 0;
            }
            building->repairCostB = costB;
            building->repairCostA = costA;
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetForbiddenRange") == 0) {
            char buf[64];
            int range = 0;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &range)) {
                Tfparse_ReportExpected(reader, "SetForbiddenRange", buf);
                return 0;
            }
            building->forbiddenRange = range;
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
        } else if (strcmp(token, "SetForbiddenException") == 0) {
            if (!readFlagKeyword(reader, &building->flags, 0x4u)) {
                return 0;
            }
        } else if (strcmp(token, "IsBridge") == 0) {
            if (!readFlagKeyword(reader, &building->flags, 0x100u)) {
                return 0;
            }
        } else if (strcmp(token, "IsNotBuilderEater") == 0) {
            if (!readFlagKeyword(reader, &building->flags, 0x1000u)) {
                return 0;
            }
        } else if (strcmp(token, "IsBuiltFromEdge") == 0) {
            if (!readFlagKeyword(reader, &building->flags, 0x2000u)) {
                return 0;
            }
        } else if (strcmp(token, "GivesMiniMap") == 0) {
            if (!readFlagKeyword(reader, &building->flags, 0x800u)) {
                return 0;
            }
        } else if (strcmp(token, "IsTeleport") == 0) {
            char buf[64];
            int range = 0;
            void *explosion;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &range)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            explosion = provisional_sub_5c080(reader, buf, 64);
            if (explosion == 0) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            building->teleportExplosion = explosion;
            building->flags |= 0x200u;
            building->teleportRange = range;
        } else if (strcmp(token, "CanRearm") == 0) {
            if (!readFlagKeyword(reader, &building->flags, 0x10u)) {
                return 0;
            }
        } else if (strcmp(token, "CanRearmFlyer") == 0) {
            if (!readFlagKeyword(reader, &building->flags, 0x20u)) {
                return 0;
            }
        } else if (strcmp(token, "CanRepair") == 0) {
            int flag = 0;
            if (!Textfile_ParseCanRepair(reader, 1, &flag)) {
                return 0;
            }
            building->flags = (building->flags & ~0x8u) | (((unsigned int)flag & 1u) << 3);
        } else if (strcmp(token, "CanHeal") == 0) {
            int flag = 0;
            if (!Textfile_ParseCanHeal(reader, 1, &flag)) {
                return 0;
            }
            building->flags = (building->flags & ~0x80u) | (((unsigned int)flag & 1u) << 7);
        } else if (strcmp(token, "ActivePart") == 0) {
            if (!Tfbuild_ReadActivePart(building, reader, 1, "ActivePart")) {
                return 0;
            }
        } else if (strcmp(token, "AssociatedUnit") == 0) {
            if (!Tfbuild_ReadAssociatedUnit(building, reader, 1, "AssociatedUnit")) {
                return 0;
            }
        } else if (strcmp(token, "CanMake") == 0) {
            if (!readFlagKeyword(reader, &building->flags, 0x40u)) {
                return 0;
            }
        } else if (strcmp(token, "SetSpyType") == 0) {
            if (!Tfbuild_ParseSpyType(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "SetVulnerability") == 0) {
            int vType = 0;
            int vValue = 0;
            if (!Textfile_ParseVulnerability(reader, 1, &vType, &vValue)) {
                return 0;
            }
            building->vulnerabilityType = (short)vType;
            building->vulnerabilityValue = (short)vValue;
        } else if (strcmp(token, "MakesCrater") == 0) {
            int crater = 0;
            if (!Tfparse_ReadInteger(reader, &crater)) {
                return 0;
            }
            building->flags =
                (building->flags & ~0x007f8000u) | (((unsigned int)(crater + 1) & 0xffu) << 15);
        } else if (strcmp(token, "SetHealthExplosion") == 0) {
            if (!provisional_ReadSetHealthExplosion(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "SetEfficiencyHitPoints") == 0) {
            if (!Tfmap_ParseEfficiencyHitPoints(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "SetEfficiencyResource") == 0) {
            if (!Tfmap_ParseEfficiencyResource(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "SetTransportUnit") == 0) {
            if (!Tfbuild_ReadTransportUnit(building, reader, 1)) {
                return 0;
            }
        } else if (strcmp(token, "SetRepairAnimation") == 0) {
            if (!readSpriteSection(reader, &building->repairAnimation)) {
                return 0;
            }
        } else if (strcmp(token, "SetRearmAnimation") == 0) {
            if (!readSpriteSection(reader, &building->rearmAnimation)) {
                return 0;
            }
        } else if (strcmp(token, "SetResourceSaleAnimation") == 0) {
            if (!readSpriteSection(reader, &building->resourceSaleAnimation)) {
                return 0;
            }
        } else if (strcmp(token, "SetBoardAnimation") == 0) {
            if (!readSpriteSection(reader, &building->boardAnimation)) {
                return 0;
            }
        } else if (strcmp(token, "SetConstructAnimation") == 0) {
            if (!readSpriteSection(reader, &building->constructAnimation)) {
                return 0;
            }
        } else if (strcmp(token, "SetIdleAnimation") == 0) {
            if (!readSpriteSection(reader, &building->idleAnimation)) {
                return 0;
            }
        } else if (strcmp(token, "SetDestructAnimation") == 0) {
            if (!readSpriteSection(reader, &building->destructAnimation)) {
                return 0;
            }
        } else if (strcmp(token, "SetUpgradeAnimation") == 0) {
            if (!readSpriteSection(reader, &building->upgradeAnimation)) {
                return 0;
            }
        } else if (strcmp(token, "SetSellActionIndicator") == 0) {
            if (!readActionIndicator(reader, &building->sellActionIndicator)) {
                return 0;
            }
        } else if (strcmp(token, "SetRepairActionIndicator") == 0) {
            if (!readActionIndicator(reader, &building->repairActionIndicator)) {
                return 0;
            }
        } else if (strcmp(token, "SetPowerUpActionIndicator") == 0) {
            if (!readActionIndicator(reader, &building->powerUpActionIndicator)) {
                return 0;
            }
        } else if (strcmp(token, "SetPowerDownActionIndicator") == 0) {
            if (!readActionIndicator(reader, &building->powerDownActionIndicator)) {
                return 0;
            }
        } else if (strcmp(token, "SetPackActionIndicator") == 0) {
            if (!readActionIndicator(reader, &building->packActionIndicator)) {
                return 0;
            }
        } else if (strcmp(token, "SetInterface") == 0) {
            char buf[64];
            int ifaceA = 0;
            int ifaceB = 0;
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &ifaceA)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, buf, &ifaceB)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            building->interfaceA = ifaceA;
            building->interfaceB = ifaceB;
        } else if (strcmp(token, "SetDeathSfx") == 0) {
            char buf[64];
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadStringToken(reader, buf, 64)) {
                Tfparse_ReportExpected(reader, "", buf);
                return 0;
            }
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            Sound_CreateEffect(building->deathSfx, buf, 80);
        } else {
            g_reportFile = TFBUILD_SOURCE_PATH;
            g_reportLine = 2542;
            Game_Report(1, "Unexpected function [%s]", token);
            return 0;
        }
    }

    return 0;
}

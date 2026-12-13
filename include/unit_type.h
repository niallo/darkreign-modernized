#pragma once

struct EffectType;
struct PartType;
struct Sprite;

struct UnitPartInfo {
    int count;
    PartType *types[3];
};

struct UnitType {
    int index;
    char name[64], symbol[64];
    unsigned char unknown84[0x94 - 0x84];
    Sprite *menuSprite;
    unsigned char unknown98[0xa8 - 0x98];
    Sprite *fielda8Sprite;
    unsigned char unknownac[0xec - 0xac];
    EffectType *effects;
    int moveMode;
    int moveLevel;
    int defaultAttackMode;
    unsigned char defenseType;
    unsigned char unknownfd[3];
    int vulnerability;
    unsigned char hitSize;
    unsigned char unknown105[0x19c - 0x105];
    int maxHealth;
    unsigned char unknown1a0[0x1ad - 0x1a0];
    unsigned char speed;
    unsigned char seeingRange;
    unsigned char unknown1af[0x1b4 - 0x1af];
    int buildingSrcDstCount;
    unsigned char unknown1b8[0xce4 - 0x1b8];
    unsigned int flags;
    union {
        unsigned char unknownce8[0xf90 - 0xce8];
        struct {
            unsigned char unknownce8Pad[0xe94 - 0xce8];
            void *morphTargetType;
        };
        struct {
#ifdef DR_PORT_LP64
            unsigned char morphPad[3968 - 3320];
#else
            unsigned char morphPad[0xf60 - 0xce8];
#endif
            struct ExplosionType *morphUnitExplosion;
            int morphUnitValue;
            struct ExplosionType *morphOverlayExplosion;
            int morphOverlayValue;
        };
    };
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_partinfo[32];
#endif
    UnitPartInfo partinfo;
    union {
        unsigned char unknownfa0[0xfc8 - 0xfa0];
        struct {
            unsigned short unknownfa0Lo;
            unsigned short prereqId;
        };
    };
};

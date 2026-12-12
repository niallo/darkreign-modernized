#pragma once

struct AnimType;
struct ExplosionType;

struct WeaponDefinition {
    unsigned char unknown00[0x40];
    int mode;
    float range;
    union {
        unsigned char unknown48[8];
        struct {
            int maxRangeTiles;
            int minRangeTiles;
        };
    };
    int field50;
    int firingInterval;
    int unknown58;
    int splashDamage;
    int unknown60;
    float speed;
    unsigned char unknown68[0x7c - 0x68];
    AnimType *animation;
    int field80;
    ExplosionType *smokeExplosion;
    ExplosionType *hitExplosion;
    ExplosionType *effect;
    unsigned char unknown90[4];
    int damage;
    unsigned char unknown98[0x9d - 0x98];
    unsigned char canShootFlyers;
    unsigned char canShootGround;
    unsigned char unknown9f[0xd0 - 0x9f];
    unsigned char hasSelfDestruct;
    unsigned char unknownd1[0xe4 - 0xd1];
    alignas(8) char sound;
};

struct WeaponSlot {
    WeaponDefinition *weapon;
    unsigned char unknown04[8];
};

struct PartType {
    unsigned char unknown00[40];
    WeaponSlot weapons[4];
    int weaponCount;
};

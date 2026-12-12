#pragma once

#include "dr_types.h"
#include "anim.h"
#include "projectile.h"
#include "unit_id_handle.h"

struct SortDisplayElement;

struct Projectile {
    int id;
    WeaponDefinition *weapon;
    UnitId owner;
    alignas(8) ProjectileTarget target;
    unsigned char _dr_lp64_target_pad[12]; // total 32B TargetRecord
    int team;
    float remaining;
    AimVector position, velocity, normal, destination;
    float speed;
    int direction;
    SortDisplayElement *display;
    AnimIterator animation;
    int field78, field7c;
    char unknown80[16];
    Projectile *next, *previous;
};
DR_I386_SIZE_CHECK(CheckProjectileSize, sizeof(Projectile) == 0x98);

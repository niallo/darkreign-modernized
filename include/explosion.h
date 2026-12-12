#pragma once

#include "anim.h"
#include "unit_part_id.h"

struct ExplosionType;
struct ExplosionAnimationType;
struct SortDisplayElement;
struct Explosion;

struct ExplosionAnimation {
    SortDisplayElement *display;
    AnimIterator iterator;
    int variant;
    ExplosionAnimation *previous;
    ExplosionAnimation *next;
};

struct ExplosionId {
    Explosion *explosion;
    int id;
};

struct ExplosionPosition {
    int x;
    int y;
};

struct Explosion {
    int id;
    ExplosionType *type;
    int stopped;
    ExplosionAnimationType *schedule;
    int elapsedTicks;
    ExplosionAnimation *animations;
    UnitPartId attached;
    int tracksPart;
    int palette;
    int frame;
    int direction;
    ExplosionPosition position;
    Sprite *sprite;
    Explosion *previous;
    Explosion *next;
};

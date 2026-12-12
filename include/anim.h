#pragma once

struct AnimType;
struct AnimSpan;
struct Sprite;

struct AnimIterator {
    AnimType *type;
    AnimSpan *span;
    int frame;
    int step;
    int ticksLeft;
    Sprite *sprite;
    int spriteFrame;
    unsigned char finished;
    unsigned char frameChanged;
    unsigned char typeChanged;
    unsigned char looping;
};

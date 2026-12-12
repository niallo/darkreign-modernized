#pragma once

#include "path.h"

struct SquadMember;
struct EffectType;

struct PathCoord {
    int x;
    int y;
};

struct PathSearchState {
    SquadMember *unit;
    int unknown04;
    PathCoord spos;
    PathCoord cpos;
    PathCoord dpos;
    PathCoord best;
    unsigned bestDist;
    unsigned goalRadius;
    unsigned iterThisTick;
    unsigned iterTotal;
    int unknown38;
};

struct TraceArm {
    unsigned char active;
    unsigned char pad01[3];
    int dir;
    int x;
    int y;
    int steps;
};

struct TraceState {
    EffectType *effects;
    int startX;
    int startY;
    int destX;
    int destY;
    TraceArm arms[2];
    int hitX;
    int hitY;
    unsigned minX;
    unsigned minY;
    unsigned maxX;
    unsigned maxY;
    int winningSide;
    Path revPath;
    int unknown64;
    int unknown68;
    int lineDy;
    int lineDx;
};

extern "C" {
extern PathSearchState g_activeSearchUnit;
extern TraceState g_pathSearchTraceState;
}

#include "part_type.h"
#include "unit_part.h"

struct TurningPart : UnitPart {
    TurningPart *parent;
};

#include <stddef.h>
struct TurningPartType {
    unsigned char unknown00[40];
    WeaponSlot weapons[4];
    int weaponCount;
    int turnStep;  // LP64: 108 (PartRecord::field54)
    int turnLimit; // LP64: 112 (PartRecord::field58)
};
#ifdef DR_PORT_LP64
static_assert(offsetof(TurningPartType, turnStep) == 108, "TurningPartType::turnStep LP64 offset");
static_assert(offsetof(TurningPartType, turnLimit) == 112, "TurningPartType::turnLimit LP64 offset");
#endif

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall applyPartTurn(TurningPart *part, int delta);

extern const char partsTurnCondition806[];
extern const char partsTurnFile806[];
extern const char partsTurnCondition807[];
extern const char partsTurnFile807[];
}

static inline int wrapDirection(int angle) {
    return angle & 0xffffff;
}

static inline int partRelativeDirection(const TurningPart *part) {
    return *reinterpret_cast<const int *>(part->unknown68 + (0x7c - 0x68));
}

static inline int clampRelative(TurningPart *part, int current, int delta) {
    int high = wrapDirection(reinterpret_cast<TurningPartType *>(part->type)->turnLimit);
    int low = wrapDirection(-high);
    int relative = wrapDirection(current - static_cast<int>(part->parent->direction) + delta);
    if (!low && !high)
        relative = low;
    else if (relative >= 0x800000 && relative < low)
        relative = low;
    else if (relative < 0x800000 && relative > high)
        relative = high;
    return relative;
}

static inline void turnParent(TurningPart *part, int wanted, int sign) {
    while (part) {
        int current = static_cast<int>(part->direction);
        int next = current;
        TurningPartType *type = reinterpret_cast<TurningPartType *>(part->type);
        int step = type->turnStep;
        if (sign > 0) {
            next += step;
            if (wrapDirection(wanted - next) >= 0x800000)
                next = wanted;
        } else {
            next -= step;
            if (wrapDirection(wanted - next) < 0x800000)
                next = wanted;
        }
        int delta = next - current;
        if (!part->kind && !part->motionState) {
            if (!part->parent) {
                applyPartTurn(part, delta);
                return;
            }
            int angle = clampRelative(part, current, delta);
            if (partRelativeDirection(part) != angle) {
                applyPartTurn(part, delta);
                return;
            }
        }
        part = part->parent;
    }
}

extern "C" int __fastcall turnPart(TurningPart *part, unsigned wanted) {
    if (!part)
        Game_Assert(806, partsTurnFile806, partsTurnCondition806);
    if (!part->type)
        Game_Assert(807, partsTurnFile807, partsTurnCondition807);
    int next = static_cast<int>(part->direction);
    TurningPartType *type = reinterpret_cast<TurningPartType *>(part->type);
    int step = type->turnStep;
    int sign;
    if (wrapDirection(static_cast<int>(wanted) - next) < 0x800000) {
        sign = 1;
        next += step;
        if (wrapDirection(static_cast<int>(wanted) - next) >= 0x800000)
            next = static_cast<int>(wanted);
    } else {
        sign = -1;
        next -= step;
        if (wrapDirection(static_cast<int>(wanted) - next) < 0x800000)
            next = static_cast<int>(wanted);
    }
    if (part->parent) {
        int high = wrapDirection(type->turnLimit);
        int low = wrapDirection(-high);
        int relative = wrapDirection(next - static_cast<int>(part->parent->direction));
        if (low >= 0x800000)
            low -= 0x1000000;
        if (relative >= 0x800000)
            relative -= 0x1000000;
        if (relative < low)
            turnParent(part->parent, static_cast<int>(wanted), -1);
        else if (relative > high)
            turnParent(part->parent, static_cast<int>(wanted), 1);
        next = wrapDirection(static_cast<int>(part->parent->direction) + relative);
        if (sign <= 0) {
            if (wrapDirection(static_cast<int>(wanted) - next) < 0x800000)
                next = static_cast<int>(wanted);
        } else if (wrapDirection(static_cast<int>(wanted) - next) >= 0x800000) {
            next = static_cast<int>(wanted);
        }
    }
    int delta = next - static_cast<int>(part->direction);
    applyPartTurn(part, delta);
    return delta;
}

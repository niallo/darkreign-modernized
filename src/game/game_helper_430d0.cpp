// LP64 override for src/game_helper_430d0.cpp (Unit_UpdateMoveCurvePosition, RVA 0x430d0).
// Uses canonical LP64 SquadMember (unit.h) unknown134/unknown1c8 offsets matching
// port/overrides/unitmove_43330.cpp and port/overrides/unitmove_update.cpp.

#include "unit.h"
#include "unit_part.h"

struct MoveCurvePoint {
    signed char dx;
    signed char dy;
    signed char deltaAngle;
};

static inline int &unitPixelX(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown134 + 0);
}
static inline int &unitPixelY(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown134 + 4);
}
static inline int unitPrevTileX(const SquadMember *u) {
    return *reinterpret_cast<const int *>(u->unknown1c8 + 8);
}
static inline int unitPrevTileY(const SquadMember *u) {
    return *reinterpret_cast<const int *>(u->unknown1c8 + 12);
}
static inline unsigned char unitMoveCurveStep(const SquadMember *u) {
    return u->unknown1c8[0x1da - 0x1c8];
}
static inline unsigned char unitMoveBaseAngle(const SquadMember *u) {
    return u->unknown1c8[0x1db - 0x1c8];
}
static inline unsigned char unitMoveFlipX(const SquadMember *u) {
    return u->unknown1c8[0x1dd - 0x1c8];
}
static inline unsigned char unitMoveFlipY(const SquadMember *u) {
    return u->unknown1c8[0x1de - 0x1c8];
}
static inline unsigned char unitMoveSwapXY(const SquadMember *u) {
    return u->unknown1c8[0x1df - 0x1c8];
}
static inline const MoveCurvePoint *unitMoveCurve(const SquadMember *u) {
    return *reinterpret_cast<const MoveCurvePoint *const *>(u->unknown1c8 + 28);
}

extern "C" {
int __fastcall provisional_sub_6d210(SquadMember *unit);
int __fastcall provisional_sub_6d240(SquadMember *unit);
void __fastcall Parts_RotateToAngle(UnitPart *parts, int angle);
void __fastcall Parts_SetFacingImmediate(UnitPart *parts, int angle);

void __fastcall Unit_UpdateMoveCurvePosition(SquadMember *unit) {
    const MoveCurvePoint *curve = unitMoveCurve(unit);
    if (!curve)
        return;
    const MoveCurvePoint *point = &curve[unitMoveCurveStep(unit)];
    int dx = point->dx;
    int dy = point->dy;

    if (unitMoveFlipX(unit))
        dx = -dx;
    if (unitMoveFlipY(unit))
        dy = -dy;
    if (unitMoveSwapXY(unit)) {
        int temp = dx;
        dx = dy;
        dy = temp;
    }

    unitPixelX(unit) = unitPrevTileX(unit) * 24 + dx;
    unitPixelY(unit) = unitPrevTileY(unit) * 24 + dy;

    int angle = (point->deltaAngle + unitMoveBaseAngle(unit)) & 0xff;
    if (provisional_sub_6d210(unit) || provisional_sub_6d240(unit))
        Parts_SetFacingImmediate(unit->parts, angle);
    else
        Parts_RotateToAngle(unit->parts, angle);
}
}

#pragma once
#include "unit_part.h"
struct Sprite;
struct PartDrawInfo {
    union {
        struct { Sprite *sprite; int frame, animation; };
        struct { Sprite *sprite; int frame, animation; } prefix;
    };
    int extra;
};
// Parts.c draw record at +0x50, observed by SetDrawInfo at RVA 0x67ca0.
// This partial view retains the original UnitPart declaration for other owners.
// Raw-storage aliasing is pinned to the VC4.2 profile and verified in the TU.
struct UnitPartDrawView {
    unsigned char unknown00[120];
#ifdef DR_PORT_LP64
    union {
        PartDrawInfo draw;
        struct {
            unsigned char _dr_lp64_draw_bytes[20];
            unsigned char useWeaponAnimation;
        };
    };
#else
    PartDrawInfo draw;
    unsigned char useWeaponAnimation;
#endif
};
inline UnitPartDrawView &partDrawView(const UnitPart *part) {
    return *reinterpret_cast<UnitPartDrawView *>(const_cast<UnitPart *>(part));
}

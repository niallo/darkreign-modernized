// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x41b10, 0x41b44) (52 bytes).
// Reconstructed Unitmove.c predicate (provisional_sub_41b10 -> Unit_CanDisguiseAsOverlay).
// Returns 1 if the unit is in an eligible special mode (0, 2, or 3), its UnitType
// supports overlay disguise (flags & 0x2), and the target OverlayType allows
// disguising (flags & 0x1); otherwise returns 0.

#include "overlay_type.h"
#include "unit_full.h"
#include "unit_type.h"

extern "C" int __fastcall Unit_CanDisguiseAsOverlay(Unit *unit, OverlayType *overlayType) {
    if ((unit->specialMode == 0 || unit->specialMode == 2 || unit->specialMode == 3) &&
        (unit->type->flags & 2) &&
        (overlayType->flags & 1)) {
        return 1;
    }
    return 0;
}

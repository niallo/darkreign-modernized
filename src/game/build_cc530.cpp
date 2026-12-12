// LP64 override for src/build_cc530.cpp (@Build_GetStatusFlag@4).
// Uses canonical LP64 Building::unknown110 (offset 464) from building_full.h.

#include "building_full.h"

extern "C" unsigned char __fastcall Build_GetStatusFlag(const Building *building) {
    return static_cast<unsigned char>(building->unknown110);
}

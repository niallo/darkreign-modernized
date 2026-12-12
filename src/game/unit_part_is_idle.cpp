// GOG 2.1.0.46 DKREIGN.EXE (decoded sha256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// RVA 0x69f50 (VA 0x469f50), 23 bytes, profile vc42-squad.
// Existing binding: @UnitPart_IsIdle@4 (legacy alias: @provisional_sub_69f50@4).
//
// Returns 1 if the unit part has both kind == 0 (+0x08) and motionState == 0 (+0x2c),
// otherwise returns 0.

#include "unit_part.h"

extern "C" int __fastcall UnitPart_IsIdle(UnitPart *part) {
    if (part->kind == 0 && part->motionState == 0) {
        return 1;
    }
    return 0;
}

// LP64 override for src/parts_rotate_to_angle.cpp (Parts_RotateToAngle).
// Uses canonical LP64 UnitPart layout.

#include "unit_part.h"

extern "C" {
void __fastcall applyPartTurn(UnitPart *part, int delta);
}

extern "C" void __fastcall Parts_RotateToAngle(UnitPart *part, int targetAngle) {
    applyPartTurn(part, (targetAngle << 16) - (int)part->direction);
    if (part->kind == 1 || part->kind == 3) {
        *reinterpret_cast<unsigned int *>(part->unknown0c) = part->direction;
    }
}

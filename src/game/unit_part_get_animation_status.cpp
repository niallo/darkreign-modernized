// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// (decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Retail span: [0x68e70, 0x68e95) (37 bytes)
// Legacy binding to rename: @provisional_sub_68e70@4 -> @UnitPart_GetAnimationStatus@4
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Inspects a part's animation mode (+0x6c), current frame (+0x58), and stopFrame (+0x70):
// returns 2 when mode == 1, 1 when mode == 0 or frame == stopFrame, and 0 otherwise.

#include "firing_part.h"

extern "C" int __fastcall UnitPart_GetAnimationStatus(const FiringPart *part) {
    if (part->mode == 1) {
        return 2;
    }
    if (part->mode != 0 && part->frame != part->stopFrame) {
        return 0;
    }
    return 1;
}

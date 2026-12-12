// Reconstruction of Unitmisc.c routine at RVA 0x6fff0 (87 bytes).
// Target: GOG 2.1.0.46 DKREIGN.EXE (decoded build/game.pe SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
//
// Calling convention: __fastcall(SquadMember *unit in ECX, int x in EDX, int y on stack),
// callee cleans 4 bytes (ret 4 -> @Unit_CanFireAtGround@12), returning int (1 if any
// attached part can fire at the ground target (x, y), 0 otherwise).
// Verified against caller at RVA 0xb039d (ECX = unit, EDX = x, stack arg = y, tests EAX).

#include "projectile.h"
#include "unit.h"
#include "unit_part.h"

struct Building;

extern "C" {
void __fastcall Target_InitFromEntity(ProjectileTarget *target, int mode,
                                      SquadMember *unit, Building *building,
                                      int x, int y);
// Existing claimed Parts.c routine at RVA 0x684c0 (semantically Part_CanFireAtTarget).
int __fastcall Part_CanFireAtTarget(UnitPart *part, ProjectileTarget *target);
}

extern "C" int __fastcall Unit_CanFireAtGround(SquadMember *unit, int x, int y) {
    ProjectileTarget target;
    Target_InitFromEntity(&target, 1, 0, 0, x, y);

    UnitPart *part = unit->parts;
    while (part) {
        if (Part_CanFireAtTarget(part, &target)) {
            return 1;
        }
        part = part->next;
    }
    return 0;
}

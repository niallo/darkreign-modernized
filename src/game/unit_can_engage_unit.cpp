// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x6ff40..0x6ff6c (44 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source unit: D:\Dev\Projects\DarkReign\Unitmisc.c (queue symbol: provisional_sub_6ff40).
// Semantic name: Unit_CanEngageUnit (@Unit_CanEngageUnit@8).
//
// Initializes a unit-mode (mode 2) ProjectileTarget for targetUnit with (-1, -1)
// coordinates and delegates to UnitAct_CanEngageTarget(unit, &target).

#include "projectile.h"
#include "unit.h"

struct Building;

extern "C" {
void __fastcall Target_InitFromEntity(ProjectileTarget *target, int mode,
                                      SquadMember *unit, Building *building,
                                      int x, int y); // RVA 0xc0980
int __fastcall UnitAct_CanEngageTarget(SquadMember *unit, ProjectileTarget *target); // RVA 0x41590

int __fastcall Unit_CanEngageUnit(SquadMember *unit, SquadMember *targetUnit) {
    ProjectileTarget target;
    Target_InitFromEntity(&target, 2, targetUnit, 0, -1, -1);
    return UnitAct_CanEngageTarget(unit, &target);
}
}

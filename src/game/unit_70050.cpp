// LP64 override for src/unit_70050.cpp (Unit_CanFireAtBuilding, RVA 0x70050).
// Allocates a 32-byte 8-byte-aligned TargetRecord buffer on the stack for
// Target_InitFromEntity (LP64 TargetRecord is 32 bytes vs i386 20 bytes).

#include "projectile.h"
#include "unit.h"
#include "unit_part.h"

struct Building {
    unsigned char unknown00[0x70];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_112_0[72];
#endif
    int tileX;
    int tileY;
};

struct Lp64TargetBuf {
    alignas(8) unsigned char bytes[32];
};

extern "C" {
void __fastcall Target_InitFromEntity(ProjectileTarget *target, int mode,
                                      SquadMember *unit, Building *building,
                                      int x, int y);
int __fastcall Part_CanFireAtTarget(UnitPart *part, ProjectileTarget *target);
}

extern "C" int __fastcall Unit_CanFireAtBuilding(SquadMember *unit, Building *building) {
    Lp64TargetBuf targetBuf = {};
    ProjectileTarget *target = reinterpret_cast<ProjectileTarget *>(targetBuf.bytes);
    Target_InitFromEntity(target, 3, 0, building, building->tileX, building->tileY);

    UnitPart *part = unit->parts;
    while (part) {
        if (Part_CanFireAtTarget(part, target)) {
            return 1;
        }
        part = part->next;
    }
    return 0;
}

// LP64 override for src/parts_check_shot.cpp (UnitPart_CheckShotCandidate).
// Uses canonical LP64 FiringPart from firing_part.h instead of i386 ShotPart offsets.
#include "firing_part.h"
#include "part_type.h"
#include "projectile.h"

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall canFire(WeaponDefinition *, void *);
int __fastcall checkShot(SquadMember *, WeaponDefinition *, void *, int);
extern const char partsShotCondition1048[] = "p";
extern const char partsShotFile1048[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char partsShotCondition1049[] = "p->type";
extern const char partsShotFile1049[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern const char partsShotCondition1050[] = "target";
extern const char partsShotFile1050[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
}

extern "C" int __fastcall UnitPart_CheckShotCandidate(FiringPart *p, ProjectileTarget *target, int flags) {
    if (!p) Game_Assert(1048, partsShotFile1048, partsShotCondition1048);
    if (!p->type) Game_Assert(1049, partsShotFile1049, partsShotCondition1049);
    if (!target) Game_Assert(1050, partsShotFile1050, partsShotCondition1050);
    if (!Target_IsValid(target)) return 1;
    for (int w = 0; w < p->type->weaponCount; ++w) {
        WeaponDefinition *weapon = p->type->weapons[w].weapon;
        if (p->timers[w].remaining > 0 && canFire(weapon, target))
            return checkShot(p->unit, weapon, target, flags);
    }
    return 5;
}

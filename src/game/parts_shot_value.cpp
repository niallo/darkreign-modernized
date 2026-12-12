#include "unit_part.h"
#include "part_type.h"
// Partial views use the existing recovered PART and weapon layouts. Names provisional.
struct ProjectileTarget;
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall Target_IsValid(ProjectileTarget *);
int __fastcall canFire(WeaponDefinition *, void *);
extern const char partsCondition1086[], partsCondition1087[];
extern const char retail_source_path_001e4510[], retail_source_path_001e453c[];
}
extern "C" int __fastcall provisional_sub_68680(UnitPart *p, ProjectileTarget *target) {
    if (!p) Game_Assert(1086, retail_source_path_001e4510, partsCondition1086);
    if (!p->type) Game_Assert(1087, retail_source_path_001e453c, partsCondition1087);
    if (!Target_IsValid(target)) return -1;
    for (int w = 0; w < p->type->weaponCount; ++w) {
        WeaponDefinition *weapon = p->type->weapons[w].weapon;
        // Retail reads signed remaining counters at PART+0x88, stride eight.
        int remaining = *reinterpret_cast<int *>(p->unknown84 + 4 + w * 8);
        if (remaining > 0 && canFire(weapon, target))
            return *reinterpret_cast<int *>(weapon->unknown48);
    }
    return -1;
}

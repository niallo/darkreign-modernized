// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x6a0a0, 0x6a144) (164 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Parts.c (lines 2018-2019).
// Queue symbol provenance: @provisional_sub_6a0a0@4.
// Called by Unitmove.c (@provisional_sub_421a0@4 at RVA 0x421f1) while iterating
// a unit's parts when (unit->type->flags & 0x02000000) is set.
// Scans the part's weapon slots for the first weapon with hasSelfDestruct != 0,
// initializes a unit-mode target pointing at the owning unit (part +0xb4),
// fires that weapon via Projectile_Create, and returns 1 (or 0 if none found).
// Note: UnitPart::owner at +0xb4 can be promoted into include/unit_part.h during integration.

#include "part_type.h"
#include "projectile.h"
#include "retail_strings.h"
#include "unit_part.h"
#include "unit_state.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

// Externally bound retail .data string symbols (Parts.c lines 2018-2019).
extern const char g_partsSelfDestructCondPart[];     // RVA 0x1e4de0 ("p")
extern const char g_partsSelfDestructFileLine2018[]; // RVA 0x1e4de4 ("D:\\Dev\\Projects\\DarkReign\\Parts.c")
extern const char g_partsSelfDestructCondType[];     // RVA 0x1e4e08 ("p->type")
extern const char g_partsSelfDestructFileLine2019[]; // RVA 0x1e4e10 ("D:\\Dev\\Projects\\DarkReign\\Parts.c")
}

static inline SquadMember *partOwner(const UnitPart *part) {
    // UnitPart::owner at +0xb4 (see src/parts_create.cpp and src/parts_get_position.cpp).
    return *reinterpret_cast<SquadMember *const *>(part->unknown84 + (0xb4 - 0x84));
}

extern "C" int __fastcall UnitPart_FireSelfDestruct(UnitPart *part) {
    if (!part)
        DR_ASSERT_AT(2018, g_partsSelfDestructFileLine2018, g_partsSelfDestructCondPart, "p");
    if (!part->type)
        DR_ASSERT_AT(2019, g_partsSelfDestructFileLine2019, g_partsSelfDestructCondType, "p->type");

    for (int i = 0; i < part->type->weaponCount; ++i) {
        if (part->type->weapons[i].weapon->hasSelfDestruct) {
            ProjectileId shot;
            ProjectileTarget target;
            Target_InitFromEntity(&target, 2, partOwner(part), 0, -1, -1);
            Projectile_Create(&shot, part->type->weapons[i].weapon, &target, part);
            return 1;
        }
    }
    return 0;
}

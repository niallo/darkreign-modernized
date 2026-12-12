// LP64 override for src/unit_cancel_700b0.cpp (Unit_ToggleAlternateType, RVA 0x700b0).
// Uses canonical LP64 SquadMember (unit.h) and UnitType (unit_type.h).

#include "retail_strings.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"

static inline int unitTypeAlternateAnim(const UnitType *ut) {
    // morphTargetType is at LP64 3752 (8 bytes -> 3760); alternateAnim immediately follows it at 3760.
    return *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(ut) + 3760);
}

extern "C" {
extern const char condition_1e6944[];
extern const char retail_source_path_001e6948[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
SquadMember *__fastcall provisional_ConvertUnit(SquadMember *u, UnitType *ut, int keepId);
void __fastcall Anim_Start(UnitPart *part, int id, int speed, int mode);

SquadMember *__fastcall Unit_ToggleAlternateType(SquadMember *u) {
    int anim = 0;

    if (!u) {
        DR_ASSERT_FILE_AT(2553, retail_source_path_001e6948,
                          "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c",
                          condition_1e6944, "u");
    }

    if (u->morphUnitType) {
        u = provisional_ConvertUnit(u, static_cast<UnitType *>(u->morphUnitType), 1);
        if (u) {
            anim = unitTypeAlternateAnim(u->type);
        }
    } else if (u->type->flags & 0x2000) {
        UnitType *origType = u->type;
        anim = unitTypeAlternateAnim(origType);
        u = provisional_ConvertUnit(u, static_cast<UnitType *>(origType->morphTargetType), 1);
        if (u) {
            u->morphUnitType = origType;
        }
    } else {
        return u;
    }

    if (u) {
        for (UnitPart *part = u->parts; part; part = part->next) {
            Anim_Start(part, anim, 0x10000, 2);
        }
        u->flags |= 0x10;
    }

    return u;
}
}

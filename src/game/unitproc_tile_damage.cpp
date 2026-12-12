// Provisional recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x180d0.
// Names inferred from use; shared layout snapshots accompany this TU.
#include "unit.h"
#include "unit_type.h"
#include "map_element.h"

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char g_unitprocUnitCondition[];
extern const char retail_source_path_001c97f8[], retail_source_path_001c9820[];
MapElement *__fastcall Line_MapElementAt(int, int, const char *, int);
int __fastcall provisional_sub_16640(int, int *);
int __fastcall provisional_sub_165e0(int, int, int *);
int __fastcall provisional_Damage_0576f0(int);
int __fastcall Damage_Calculate(int, int, int, int, int, int, int *);
void __fastcall notifyOwner(SquadMember *, int);
extern unsigned g_gameTick;
}

extern "C" void __fastcall Unitproc_ApplyTileDamage(SquadMember *unit) {
    int scale, fullDamage;
    if (!unit)
        Game_Assert(299, retail_source_path_001c97f8, g_unitprocUnitCondition);
    if (unit->flags & 2) {
        MapElement *tile = Line_MapElementAt(unit->x, unit->y, retail_source_path_001c9820, 306);
        unsigned short terrain = tile->words[6] & 0x3e0;
        int effect;
        if (terrain != 0x3e0)
            effect = provisional_sub_16640((unsigned short)(terrain >> 5), &scale);
        else {
            unsigned short base = tile->words[2];
            effect = provisional_sub_165e0(base & 15, (unsigned short)((base & 0x1c0) >> 6), &scale);
        }
        if (effect != -1) {
            int damage = Damage_Calculate(provisional_Damage_0576f0(effect),
                (signed char)unit->type->defenseType, scale,
                unit->type->vulnerability, 0, 0, &fullDamage);
            if (fullDamage)
                damage = unit->health;
            if (damage) {
                notifyOwner(unit, unit->health - damage);
                *(unsigned *)(unit->unknowne4 + 0xc) = g_gameTick;
            }
        }
    }
}

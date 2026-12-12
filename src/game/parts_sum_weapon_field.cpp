#include "unit_part.h"
#include "part_type.h"

// Provisional names and field meanings; shared partial layouts are evidence views.
extern "C" void __fastcall Game_Assert(int, const char *, const char *);
extern "C" const char partsSumCondition1972[] = "p";
extern "C" const char partsSumFile1972[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";
extern "C" const char partsSumCondition1973[] = "p->type";
extern "C" const char partsSumFile1973[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c";

extern "C" int __fastcall provisional_sub_69fa0(UnitPart *p) {
    int sum = 0;
    if (!p) Game_Assert(1972, partsSumFile1972, partsSumCondition1972);
    if (!p->type) Game_Assert(1973, partsSumFile1973, partsSumCondition1973);
    for (int i = 0; i < p->type->weaponCount; ++i)
        sum += p->type->weapons[i].weapon->field50;
    return sum;
}

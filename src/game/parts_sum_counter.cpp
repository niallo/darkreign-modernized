#include "unit_part.h"
#include "part_type.h"
// Original function name and interpretation of the counter remain provisional.
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern const char partsSumCondition1990[], partsSumFile1990[];
extern const char partsSumCondition1991[], partsSumFile1991[];
}
extern "C" int __fastcall provisional_sub_6a000(UnitPart *p) {
    int sum = 0;
    if (!p) Game_Assert(1990, partsSumFile1990, partsSumCondition1990);
    if (!p->type) Game_Assert(1991, partsSumFile1991, partsSumCondition1991);
    for (int i = 0; i < p->type->weaponCount; ++i)
        sum += reinterpret_cast<int *>(p->unknown84 + 4)[i * 2];
    return sum;
}

// Provisional predicate identity; no original name or meaning assigned to +0x0c.
extern "C" {
extern const char partsPredicateCondition2004[], partsPredicateFile2004[];
}
extern "C" int __fastcall provisional_sub_6a060(UnitPart *p) {
    if (!p) Game_Assert(2004, partsPredicateFile2004, partsPredicateCondition2004);
    if (p->kind == 3 && p->direction == *reinterpret_cast<const unsigned *>(p->unknown0c))
        return 1;
    return 0;
}

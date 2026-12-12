// Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0xa7540 (70 B).
// Queue provisional symbol: provisional_sub_a7540.
// Semantic name: Tfscen_FindStringIndex.

#include <string.h>

extern "C" int __fastcall Tfscen_FindStringIndex(
    const char *const *table,
    int count,
    const char *needle
) {
    int index;
    for (index = 0; index < count; ++index) {
        if (_strcmpi(table[index], needle) == 0) {
            break;
        }
    }
    if (index == count) {
        return -1;
    }
    return index;
}

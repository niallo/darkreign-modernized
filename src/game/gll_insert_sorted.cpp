#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x6a740, 0x6a795) (85 bytes).
// Legacy binding: @provisional_sub_6a740@12 -> semantic name @GLL_InsertSorted@12.
// Moves the generic linked list cursor to the first element, advances while not
// off-right and compare(data, currentData) > 0, then inserts `data` before the
// current cursor position via GLL_InsertBefore.

#include "genllist_types.h"

extern "C" {

typedef int (__fastcall *GenListCompareFn)(int lhs, int rhs);

extern void __fastcall provisional_sub_6ac30(GenList *gll);      // RVA 0x6ac30
extern int __fastcall GLL_GetCurrentReference(GenList *gll);    // RVA 0x6ab30
extern void __fastcall provisional_sub_6ae90(GenList *gll);         // RVA 0x6ae90
extern int __fastcall GLL_InsertBefore(GenList *gll, dr_iptr data); // RVA 0x6a390

int __fastcall GLL_InsertSorted(GenList *gll, int data, GenListCompareFn compare)
{
    provisional_sub_6ac30(gll);
    while (!GLL_OffRight(gll) && compare(data, GLL_GetCurrentReference(gll)) > 0) {
        provisional_sub_6ae90(gll);
    }
    return GLL_InsertBefore(gll, data);
}

} // extern "C"

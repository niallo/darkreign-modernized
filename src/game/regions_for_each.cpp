#include "genllist_types.h"

extern "C" {

// Retail global regions list pointer at RVA 0x330334 (bound as _regions_330334).
extern GenList *regions_330334;

// Canonical GLL bindings in config/bindings.json:
// 0x6ac30 (@GLL_MoveToFirst@4), 0x6ab30 (@GLL_GetCurrentNode@4), 0x6ae90 (@GLL_MoveNext@4).
extern void __fastcall provisional_sub_6ac30(GenList *gll);
extern void *__fastcall GLL_GetCurrentReference(GenList *gll);
extern void __fastcall provisional_sub_6ae90(GenList *gll);

typedef int (__fastcall *RegionForEachCallback)(void *region, void *userArg);

// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x56100 (95 bytes, [0x56100, 0x5615f)).
// Provisional queue handle: sub_56100.
int __fastcall Regions_ForEach(RegionForEachCallback callback, void *userArg)
{
    int result = 0;

    if (regions_330334 != NULL) {
        provisional_sub_6ac30(regions_330334);
        while (!result) {
            if (GLL_OffRight(regions_330334)) {
                break;
            }
            result = callback(GLL_GetCurrentReference(regions_330334), userArg);
            GLL_GetCurrentReference(regions_330334);
            provisional_sub_6ae90(regions_330334);
        }
    }

    return result;
}

}

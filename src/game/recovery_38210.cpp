#include "building_full.h"
#include "tfparse.h"
#include "retail_strings.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerPair(TextReader *, int *, int *);
extern char g_tfbuildSellToken[];
extern char g_tfbuildSellExpected[];
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x38210, formerly provisional_sub_38210.
// Semantic name inferred from SetSell. The shared BuildingType fields at
// +0x150/+0x154 retain their existing provisional names; this reader establishes
// sale-setting behavior but does not establish their original source names.
extern "C" unsigned __fastcall Tfbuild_ReadSell(
    BuildingType *building, TextReader *reader, int keywordRead) {
    char token[64];
    int saleValue, saleTime;
    if (!keywordRead && !Tfparse_ExpectToken(
            reader, DR_STR(g_tfbuildSellToken, "SetSell"), token)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfbuildSellExpected, "SetSell"), token);
        return 0;
    }
    if (!Tfparse_ReadIntegerPair(reader, &saleValue, &saleTime))
        return 0;
    building->unknown150 = saleValue;
    if (saleValue < 0)
        building->unknown150 = -1;
    if (saleTime >= 0)
        building->cancelBuildTime = saleTime;
    else
        building->cancelBuildTime = 1;
    return 1;
}

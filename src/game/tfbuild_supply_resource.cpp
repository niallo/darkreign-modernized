// LP64 override for src/tfbuild_supply_resource.cpp (provisional_ReadSupplyResource).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"
#include "tfparse.h"
#include "game_report.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerQuad(TextReader *, int *, int *, int *, int *);
extern char supplyResourceKeyword[];
extern char supplyResourceExpectedKeyword[];
extern char retail_source_path_001d2f28[];
extern char invalidSupplyResource[];
}

extern "C" unsigned __fastcall provisional_ReadSupplyResource(
    BuildingType *building, TextReader *reader, int keywordRead) {
    char token[64];
    int slot, unusedValue, resource, amount;
    if (!keywordRead && !Tfparse_ExpectToken(reader, supplyResourceKeyword, token)) {
        Tfparse_ReportExpected(reader, supplyResourceExpectedKeyword, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerQuad(reader, &slot, &unusedValue, &resource, &amount))
        return 0;
    if (slot >= 0 && slot < 5 && resource >= 0 && resource < 5 &&
        unusedValue >= 0 && amount >= 0) {
        building->resources[slot].unknown08[4] = resource; // i386 +0x19c
        building->resources[slot].unknown08[5] = amount;   // i386 +0x1a0
        return 1;
    }
    g_reportFile = retail_source_path_001d2f28;
    g_reportLine = 483;
    Game_Report(1, invalidSupplyResource, building->description,
                slot, unusedValue, resource, amount);
    return 0;
}

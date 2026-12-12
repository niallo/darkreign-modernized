// LP64 override for src/recovered_385c0.cpp (NeedResource parser).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"
#include "tfparse.h"
#include "game_report.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerPair(TextReader *, int *, int *);
extern char needResourceKeyword[];
extern char needResourceExpectedKeyword[];
extern char retail_source_path_001d2fa4[];
extern char invalidNeedResource[];
}

extern "C" unsigned __fastcall provisional_sub_385c0(
    BuildingType *building, TextReader *reader, int keywordRead) {
    char token[64];
    int index, required;
    if (!keywordRead && !Tfparse_ExpectToken(reader, needResourceKeyword, token)) {
        Tfparse_ReportExpected(reader, needResourceExpectedKeyword, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerPair(reader, &index, &required))
        return 0;
    if (index >= 0 && index < 5 && required > 0) {
        building->resources[index].unknown08[3] = required; // i386 +0x198
        return 1;
    }
    g_reportFile = retail_source_path_001d2fa4;
    g_reportLine = 519;
    Game_Report(1, invalidNeedResource, building->description, index, required);
    return 0;
}

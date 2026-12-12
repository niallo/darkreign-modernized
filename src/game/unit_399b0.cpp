// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x399b0, 0x39a92) (226 bytes).
// Provisional Tfbuild parser for "SetRepairCost(a b)" (queue name
// provisional_sub_399b0). Owner layout beyond the two observed fields is unknown.
#include "retail_strings.h"
#include "tfparse.h"

struct BuildingRepairDefinition {
    unsigned char unknown00[0x17c];
    int repairCostSecond;   // +0x17c, second integer read
    int repairCostFirst;    // +0x180, first integer read
};

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);

extern char g_tfbuildRepairCostToken[];
extern char g_tfbuildRepairCostExpectedToken[];
extern char g_tfbuildRepairCostFirstValueExpected[];
extern char g_tfbuildRepairCostSecondValueExpected[];
}

extern "C" unsigned __fastcall Tfbuild_ReadRepairCost(
    BuildingRepairDefinition *building, TextReader *reader, int keywordRead) {
    char token[64];
    int first;
    int second;

    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_tfbuildRepairCostToken, "SetRepairCost"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildRepairCostExpectedToken, "SetRepairCost"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &first) || first < 0) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildRepairCostFirstValueExpected, "SetRepairCost"), token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &second) || second < 0) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildRepairCostSecondValueExpected, "SetRepairCost"), token);
        return 0;
    }
    building->repairCostSecond = second;
    building->repairCostFirst = first;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

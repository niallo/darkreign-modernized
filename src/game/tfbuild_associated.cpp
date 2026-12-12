#include "tfparse.h"
#include "unitinit.h"
#include "game_report.h"

// Partial view of the building record passed by the AssociatedUnit dispatcher.
struct BuildingAssociatedUnit {
    char unknown00[368];
    UnitType *associatedUnit;
    char unknown13c[700 - 376];
    unsigned : 10;
    unsigned associatedFlag : 1;
};

extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
char expectedAssociatedType[] = "-UnitType-";
char expectedAssociateFlag[] = "";
char retail_source_path_001d3268[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char undefinedAssociate[] = "Undefined associate unit type %s";
}

extern "C" unsigned __fastcall Tfbuild_ReadAssociatedUnit(
    BuildingAssociatedUnit *building, TextReader *reader, int keywordRead, const char *keyword) {
    char token[64];
    char name[64];
    int flag;
    if (!keywordRead && !Tfparse_ExpectToken(reader, keyword, token)) {
        Tfparse_ReportExpected(reader, keyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, expectedAssociatedType, name);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &flag)) {
        Tfparse_ReportExpected(reader, expectedAssociateFlag, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;
    UnitType *unit = Units_FindUnitType(name);
    if (unit) {
        building->associatedUnit = unit;
        building->associatedFlag = flag;
        return 1;
    }
    g_reportFile = retail_source_path_001d3268;
    g_reportLine = 1045;
    Game_Report(1, undefinedAssociate, name);
    return 0;
}

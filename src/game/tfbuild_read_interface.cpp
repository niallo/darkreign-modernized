// LP64 override for src/tfbuild_read_interface.cpp (Tfbuild_ReadInterface).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);

extern char g_expectedInterfaceFirst[];
extern char g_expectedInterfaceSecond[];
}

extern "C" unsigned __fastcall Tfbuild_ReadInterface(
    BuildingType *building, TextReader *reader) {
    char token[64];
    int interfaceA;
    int interfaceB;

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &interfaceA)) {
        Tfparse_ReportExpected(reader, DR_STR(g_expectedInterfaceFirst, ""), token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &interfaceB)) {
        Tfparse_ReportExpected(reader, DR_STR(g_expectedInterfaceSecond, ""), token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    building->interfaceA = interfaceA;
    building->interfaceB = interfaceB;
    return 1;
}

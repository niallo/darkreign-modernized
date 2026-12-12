#include "unitinit.h"
#include "tfparse.h"
#include "game_report.h"
#include <string.h>

// Only the accessed fields and array stride have been recovered.
struct BuildingResourceEntry {
    int amount, minimum, maximum;
    int saleAmount, saleMinimum;
    char unknown14[0x0c];
};

struct BuildingDefinition {
    unsigned int headerTag;          // 0
    void *buildEffects;              // 8
    void *field08;                   // 16
    char string0c[13];               // 24
    char string19[26];               // 37
    char string33[176 - 63];         // 63..175
    char name[64];                   // 176..239
    char description[388 - 240];     // 240..387
    int field148, field14c;          // 388, 392
    char unknown150[0xc];            // 396..407
    int packTime, unpackTime;        // 408, 412
    UnitType *transportType;         // 416
    char unknown168[0x10];           // 424..439
    int field178;                    // 440
    char unknown17c[8];              // 444..451
    BuildingResourceEntry resources[5]; // 452..611
    char unknown224[8];              // 612..619
    signed int : 8;                  // 620
    signed int field22cBits : 4;
    signed int : 20;
    char unknown230[4];              // 624
    char field234;                   // 628
    char unknown235[728 - 629];      // 629..727
    BuildingDefinition *decoy, *original; // 728, 736
    char unknown29c[816 - 744];      // 744..815 (sizeof=816)
};

extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
int __fastcall FindBuildingDefinition(const char *);
extern BuildingDefinition *g_gridBuildingTypes;
char decoyKeyword[] = "IsDecoyOf";
char decoyExpectedKeyword[] = "IsDecoyOf";
char decoyExpectedValue[] = "";
char decoyFile210[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char decoyFile217[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char decoyFile241[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char alreadyHasDecoy[] = "%s already has decoy";
char alreadyIsDecoy[] = "Can't make a decoy of %s, it's a decoy!";
char decoyLabel[] = "Decoy";
char invalidBuilding[] = "Invalid building name";
}

extern "C" unsigned __fastcall Tfbuild_ReadDecoy(
    BuildingDefinition *def, TextReader *reader, int keywordRead) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, decoyKeyword, token)) {
        Tfparse_ReportExpected(reader, decoyExpectedKeyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, decoyExpectedValue, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;
    int index = FindBuildingDefinition(token);
    if (index != -1) {
        BuildingDefinition *original = &g_gridBuildingTypes[index];
        if (original->decoy) {
            g_reportFile = decoyFile210;
            g_reportLine = 210;
            Game_Report(1, alreadyHasDecoy, original->name);
            return 0;
        }
        if (original->original) {
            g_reportFile = decoyFile217;
            g_reportLine = 217;
            Game_Report(1, alreadyIsDecoy, original->name);
            return 0;
        }
        strcpy(def->string0c, original->string0c);
        def->field08 = original->field08;
        strcpy(def->string19, original->string19);
        strcpy(def->string33, original->string33);
        memcpy(def->description, decoyLabel, sizeof(decoyLabel));
        def->field148 = original->field148 / 2;
        def->field14c = original->field14c / 2;
        def->field178 = original->field178 / 2;
        def->field234 = original->field234;
        def->field22cBits = original->field22cBits;
        original->decoy = def;
        def->original = original;
        return 1;
    }
    g_reportFile = decoyFile241;
    g_reportLine = 241;
    Game_Report(1, invalidBuilding);
    return 0;
}

#include "game_report.h"
#include "tfparse.h"
#include "unitinit.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
char transportKeyword[] = "SetTransportUnit";
char transportExpectedKeyword[] = "SetTransportUnit";
char transportExpectedType[] = "UnitType";
char transportExpectedPackTime[] = "PackTime";
char transportExpectedUnpackTime[] = "UnPackTime";
char retail_source_path_001d2c60[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char transportUnknownType[] = "Unknown type %s";
}

// Field names follow the parser diagnostics and the order of the success stores.
extern "C" unsigned __fastcall Tfbuild_ReadTransportUnit(
    BuildingDefinition *building, TextReader *reader, int keywordRead) {
    char token[64], name[64];
    int unpackTime, packTime;
    if (!keywordRead && !Tfparse_ExpectToken(reader, transportKeyword, token)) {
        Tfparse_ReportExpected(reader, transportExpectedKeyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, transportExpectedType, name);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &packTime)) {
        Tfparse_ReportExpected(reader, transportExpectedPackTime, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &unpackTime)) {
        Tfparse_ReportExpected(reader, transportExpectedUnpackTime, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;
    UnitType *type = Units_FindUnitType(name);
    if (!type) {
        g_reportFile = retail_source_path_001d2c60;
        g_reportLine = 151;
        Game_Report(1, transportUnknownType, name);
        return 0;
    }
    building->transportType = type;
    building->packTime = packTime;
    building->unpackTime = unpackTime;
    return 1;
}

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerQuad(TextReader *, int *, int *, int *, int *);
char resourceKeyword[] = "SetResource";
char expectedResourceKeyword[] = "SetResource";
char retail_source_path_001d2e3c[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char invalidResourceValues[] = "SetResource for [%s] - invalid value [%d %d %d]";
}

extern "C" unsigned __fastcall Tfbuild_ReadResource(
    BuildingDefinition *building, TextReader *reader, int keywordRead) {
    char token[64];
    int index, amount, maximum, minimum;
    if (!keywordRead && !Tfparse_ExpectToken(reader, resourceKeyword, token)) {
        Tfparse_ReportExpected(reader, expectedResourceKeyword, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerQuad(reader, &index, &amount, &maximum, &minimum))
        return 0;
    if (index < 0 || index >= 5 || amount < 0 || maximum < 0 || minimum < 0 ||
        minimum > maximum) {
        g_reportFile = retail_source_path_001d2e3c;
        g_reportLine = 405;
        Game_Report(1, invalidResourceValues, building->description, index, amount, maximum);
        return 0;
    }
    building->resources[index].amount = amount;
    building->resources[index].maximum = maximum;
    building->resources[index].minimum = minimum;
    return 1;
}

// Provisional identity: the SetResourceSale keyword describes behavior, not an
// independently recovered original function name. Only the accessed fields of
// the 0x20-byte resource entry are represented above.
extern "C" {
unsigned __fastcall Tfparse_ReadIntegerTriple(TextReader *, int *, int *, int *);
extern char saleKeyword[];
extern char saleExpectedKeyword[];
extern char retail_source_path_001d2eb0[];
extern char invalidSaleValues[];
}
extern "C" unsigned __fastcall provisional_sub_383d0(
    BuildingDefinition *building, TextReader *reader, int keywordRead) {
    char token[64];
    int index, amount, minimum;
    if (!keywordRead && !Tfparse_ExpectToken(reader, saleKeyword, token)) {
        Tfparse_ReportExpected(reader, saleExpectedKeyword, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerTriple(reader, &index, &amount, &minimum))
        return 0;
    if (index >= 0 && index < 5 && amount > 0 && minimum >= 0) {
        building->resources[index].saleAmount = amount;
        building->resources[index].saleMinimum = minimum;
        return 1;
    }
    g_reportFile = retail_source_path_001d2eb0;
    g_reportLine = 444;
    Game_Report(1, invalidSaleValues, building->description, index, amount, minimum);
    return 0;
}

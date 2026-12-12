#include "tfparse.h"
#include "game_report.h"
#include <string.h>

// Only the accessed fields and array stride have been recovered.
struct BuildingDefinition {
    unsigned char pad00[176];          // -> +0xb0 (matches canonical LP64 BuildingType)
    char name[64];                     // 176..239
    unsigned char padF0[728 - 240];    // -> 728
    BuildingDefinition *decoy, *original;        // 728, 736
    BuildingDefinition *upgradesFrom, *upgrade;  // 744, 752
    unsigned char pad2e0[816 - 760];   // total sizeof == 816
};

extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
int __fastcall FindBuildingDefinition(const char *);
extern BuildingDefinition *g_gridBuildingTypes;
char _dr_exp_decoyKeyword[] = "IsDecoyOf";
char _dr_exp_decoyExpectedKeyword[] = "IsDecoyOf";
char _dr_exp_decoyExpectedValue[] = "";
char _dr_exp_decoyFile210[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char _dr_exp_decoyFile217[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char _dr_exp_decoyFile241[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char _dr_exp_alreadyHasDecoy[] = "%s already has decoy";
char _dr_exp_alreadyIsDecoy[] = "Can't make a decoy of %s, it's a decoy!";
char _dr_exp_decoyLabel[] = "Decoy";
char _dr_exp_invalidBuilding[] = "Invalid building name";
}

#if 0
extern "C" unsigned __fastcall _dr_exp_Tfbuild_ReadDecoy(
    BuildingDefinition *def, TextReader *reader, int keywordRead) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, _dr_exp_decoyKeyword, token)) {
        Tfparse_ReportExpected(reader, _dr_exp_decoyExpectedKeyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, _dr_exp_decoyExpectedValue, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;
    int index = FindBuildingDefinition(token);
    if (index != -1) {
        BuildingDefinition *original = &g_gridBuildingTypes[index];
        if (original->decoy) {
            g_reportFile = _dr_exp_decoyFile210;
            g_reportLine = 210;
            Game_Report(1, _dr_exp_alreadyHasDecoy, original->name);
            return 0;
        }
        if (original->original) {
            g_reportFile = _dr_exp_decoyFile217;
            g_reportLine = 217;
            Game_Report(1, _dr_exp_alreadyIsDecoy, original->name);
            return 0;
        }
        strcpy(def->string0c, original->string0c);
        def->field08 = original->field08;
        strcpy(def->string19, original->string19);
        strcpy(def->string33, original->string33);
        memcpy(def->description, _dr_exp_decoyLabel, sizeof(_dr_exp_decoyLabel));
        def->field148 = original->field148 / 2;
        def->field14c = original->field14c / 2;
        def->field178 = original->field178 / 2;
        def->field234 = original->field234;
        def->field22cBits = original->field22cBits;
        original->decoy = def;
        def->original = original;
        return 1;
    }
    g_reportFile = _dr_exp_decoyFile241;
    g_reportLine = 241;
    Game_Report(1, _dr_exp_invalidBuilding);
    return 0;
}
#endif

extern "C" {
char upgradeKeyword[] = "IsUpgradeOf";
char upgradeExpectedKeyword[] = "IsUpgradeOf";
char upgradeExpectedValue[] = "";
char upgradeFile322[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char alreadyHasUpgrade[] = "%s already has upgrade";
char upgradeFile334[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char upgradeInvalidBuilding[] = "Invalid building name";
}

extern "C" unsigned __fastcall provisional_ReadIsUpgradeOf(
    BuildingDefinition *def, TextReader *reader, int keywordRead) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, upgradeKeyword, token)) {
        Tfparse_ReportExpected(reader, upgradeExpectedKeyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, upgradeExpectedValue, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;
    int index = FindBuildingDefinition(token);
    if (index != -1) {
        BuildingDefinition *base = &g_gridBuildingTypes[index];
        if (base->upgrade) {
            g_reportFile = upgradeFile322;
            g_reportLine = 322;
            Game_Report(1, alreadyHasUpgrade, base->name);
            return 0;
        }
        base->upgrade = def;
        def->upgradesFrom = base;
        return 1;
    }
    g_reportFile = upgradeFile334;
    g_reportLine = 334;
    Game_Report(1, upgradeInvalidBuilding);
    return 0;
}

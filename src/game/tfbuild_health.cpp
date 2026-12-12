#include "tfparse.h"
#include "text_reader.h"
#include "game_report.h"

struct ExplosionType;
struct HealthExplosion;
struct BuildingType {
    char unknown00[760];
    HealthExplosion *healthExplosions;
};

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
ExplosionType *__fastcall ExplosionType_Find(const char *);
unsigned __fastcall HealthExplosion_Insert(HealthExplosion **, int, unsigned, ExplosionType *);

char healthExplosionKeyword[] = "SetHealthExplosion";
char expectedHealthExplosionKeyword[] = "SetHealthExplosion";
char expectedHealthThreshold[] = "";
char expectedExplosionName[] = "";
char retail_source_path_001d3114[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char undefinedHealthExplosion[] = "Explosion type %s not defined";
}

extern "C" unsigned __fastcall provisional_ReadSetHealthExplosion(
    BuildingType *building, TextReader *reader, int keywordRead) {
    char token[64];
    char name[64];
    int threshold;
    if (!keywordRead && !Tfparse_ExpectToken(reader, healthExplosionKeyword, token)) {
        if (!reader->atEnd)
            Tfparse_ReportExpected(reader, expectedHealthExplosionKeyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &threshold)) {
        Tfparse_ReportExpected(reader, expectedHealthThreshold, token);
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, name, sizeof(name))) {
        Tfparse_ReportExpected(reader, expectedExplosionName, name);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;
    ExplosionType *effect = ExplosionType_Find(name);
    if (!effect) {
        g_reportFile = retail_source_path_001d3114;
        g_reportLine = 746;
        Game_Report(1, undefinedHealthExplosion, name);
        return 0;
    }
    return HealthExplosion_Insert(&building->healthExplosions, threshold, 0, effect) != 0;
}

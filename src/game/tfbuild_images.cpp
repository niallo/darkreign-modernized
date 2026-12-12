#include "game_error.h"
#include "tfparse.h"

struct Effects;
struct BuildEffects;

// Observed prefix of the record passed by the DefineBuilding reader.
struct BuildingType {
    unsigned unknown00;
    BuildEffects *buildEffects;
    Effects *effects;
    char image0c[13];
    char image19[13];
    char unknown26[13];
    char image33[13];
};

extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
char *__fastcall String_CopyBounded(char *, const char *, unsigned);
Effects *__fastcall provisional_overlay_lookup_at_16510(const char *);
BuildEffects *__fastcall provisional_MakeBuildEffects(Effects *);

char imageKeyword[] = "SetBuildingImages";
char expectedImageKeyword[] = "SetBuildingImages";
char expectedFirstImage[] = "";
char expectedSecondImage[] = "";
char expectedThirdImage[] = "";
char imageLookupFile[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char buildEffectsFile[] = "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c";
char missingEffects[] = "No effects for [%s]";
char failedBuildEffects[] = "Failed to make build effects for [%s]";
}

extern "C" unsigned __fastcall provisional_ReadBuildingImages(
    BuildingType *building, TextReader *reader, int keywordRead) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, imageKeyword, token)) {
        Tfparse_ReportExpected(reader, expectedImageKeyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, expectedFirstImage, token);
        return 0;
    }
    String_CopyBounded(building->image0c, token, sizeof(building->image0c));
    building->effects = provisional_overlay_lookup_at_16510(building->image0c);
    if (!building->effects) {
        g_errorFile = imageLookupFile;
        g_errorLine = 1082;
        Game_Error(4, missingEffects, building->image0c);
    }
    building->buildEffects = provisional_MakeBuildEffects(building->effects);
    if (!building->buildEffects) {
        g_errorFile = buildEffectsFile;
        g_errorLine = 1087;
        Game_Error(4, failedBuildEffects, building->image0c);
    }
    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, expectedSecondImage, token);
        return 0;
    }
    String_CopyBounded(building->image19, token, sizeof(building->image19));
    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, expectedThirdImage, token);
        return 0;
    }
    String_CopyBounded(building->image33, token, sizeof(building->image33));
    return Tfparse_ExpectCloseParen(reader) != 0;
}

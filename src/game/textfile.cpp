#include <string.h>
#include "game_error.h"

#include "tfparse.h"

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition);

#include "sprite.h"
#include "utils.h"

extern "C" {
extern const char g_spriteReloadFile[] = "D:\\Dev\\Projects\\DarkReign\\Textfile.c";
extern const char g_spriteReloadCondition[] = "sprite";
extern const char g_spriteLoadReportFile[] = "D:\\Dev\\Projects\\DarkReign\\Textfile.c";
extern const char g_spriteLoadReportFormat[] = "sprite [%s]";
extern const char g_spriteReloadFailedFile[] = "D:\\Dev\\Projects\\DarkReign\\Textfile.c";
extern const char g_spriteReloadFailedFormat[] = "Unable to reload [%s]";
extern const char g_spriteReloadLayoutFile[] = "D:\\Dev\\Projects\\DarkReign\\Textfile.c";
extern const char g_spriteReloadLayoutFormat[] = "Incompatible sprites [%s] and [%s]";
extern const char g_textCanRepairToken[] = "CanRepair";
extern const char g_textCanRepairErrorToken[] = "CanRepair";
extern const char g_textCanHealToken[] = "CanHeal";
extern const char g_textCanHealErrorToken[] = "CanHeal";
}

extern "C" unsigned __fastcall Textfile_ParseCanRepair(TextReader *reader, int keywordRead, int *enabled) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, g_textCanRepairToken, token)) {
        Tfparse_ReportExpected(reader, g_textCanRepairErrorToken, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    *enabled = 1;
    return Tfparse_ExpectCloseParen(reader) != 0;
}

extern "C" unsigned __fastcall Textfile_ParseCanHeal(TextReader *reader, int keywordRead, int *enabled) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, g_textCanHealToken, token)) {
        Tfparse_ReportExpected(reader, g_textCanHealErrorToken, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;
    *enabled = 1;
    return 1;
}

static inline Sprite *loadSpriteForReload(const char *name) {
    Sprite *replacement = Sprite_Load(name, 0, 0);
    if (!replacement) {
        g_errorFile = g_spriteLoadReportFile;
        g_errorLine = 527;
        Game_Error(0, g_spriteLoadReportFormat, name);
    }
    return replacement;
}

extern "C" void __fastcall Textfile_ReloadSprite(Sprite *sprite) {
    char name[0x104];
    if (!sprite)
        Game_Assert(541, g_spriteReloadFile, g_spriteReloadCondition);
    Path_CopyBasename(name, Sprite_GetFilename(sprite));
    Sprite *replacement = loadSpriteForReload(name);
    if (!replacement) {
        g_errorFile = g_spriteReloadFailedFile;
        g_errorLine = 550;
        Game_Error(4, g_spriteReloadFailedFormat, name);
    }
    if (sprite == replacement) {
        Sprite_Release(replacement);
        return;
    }
    if (!Sprite_Replace(sprite, replacement)) {
        g_errorFile = g_spriteReloadLayoutFile;
        g_errorLine = 570;
        Game_Error(4, g_spriteReloadLayoutFormat, Sprite_GetFilename(sprite), Sprite_GetFilename(replacement));
    }
}

extern "C" Sprite *__fastcall Textfile_LoadSprite(const char *name) {
    return loadSpriteForReload(name);
}

extern "C" {
unsigned __fastcall Tfparse_PeekToken(TextReader *, char *, int);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *);
unsigned __fastcall Tfparse_ExpectCloseBrace(TextReader *);
char g_textRequirementsKey[] = "SetRequirements";
char g_textRequirementsError[] = "SetRequirements";
char g_textTypeKey[] = "SetType";
char g_textTypeError[] = "SetType";
char g_textPrereqsKey[] = "SetPrereqs";
char g_textPrereqsError[] = "SetPrereqs";
char g_textPrereqsEnd[] = ")";
char g_textMakerKey[] = "SetMaker";
char g_textMakerError[] = "SetMaker";
char g_textMakerEnd[] = ")";
char g_textEquivalencePeek[] = "SetEquivalence";
char g_textEquivalenceKey[] = "SetEquivalence";
char g_textEquivalenceError[] = "SetEquivalence";
char g_textTechLevelPeek[] = "SetTechLevel";
char g_textTechLevelKey[] = "SetTechLevel";
char g_textTechLevelError[] = "SetTechLevel";
char g_textRequirementsFile[] = "D:\\Dev\\Projects\\DarkReign\\Textfile.c";
char g_textTechLevelRange[] = "Tech-level out of range [%d]";
}

extern "C" unsigned __fastcall Textfile_ParseRequirements(
    TextReader *reader, int keywordRead, unsigned short *type, unsigned short *makers,
    unsigned short *prereqs, unsigned short *equivalence, unsigned char *techLevel) {
    char token[64];
    int value;
    int i;
    *type = 0;
    for (i = 0; i < 8; ++i) prereqs[i] = 0;
    for (i = 0; i < 8; ++i) makers[i] = 0;
    *equivalence = 0;
    *techLevel = 0;
    if (!keywordRead && !Tfparse_ExpectToken(reader, g_textRequirementsKey, token)) {
        Tfparse_ReportExpected(reader, g_textRequirementsError, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenBrace(reader))
        return 0;

    if (!Tfparse_ExpectToken(reader, g_textTypeKey, token)) {
        Tfparse_ReportExpected(reader, g_textTypeError, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &value))
        return 0;
    *type = (unsigned short)value;
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;

    if (!Tfparse_ExpectToken(reader, g_textPrereqsKey, token)) {
        Tfparse_ReportExpected(reader, g_textPrereqsError, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    for (i = 0; i < 8; ++i) {
        if (Tfparse_PeekToken(reader, token, sizeof(token)) &&
            !memcmp(token, g_textPrereqsEnd, sizeof(g_textPrereqsEnd)))
            break;
        if (!Tfparse_ReadIntegerToken(reader, token, &value))
            return 0;
        prereqs[i] = (unsigned short)value;
    }
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;

    if (!Tfparse_ExpectToken(reader, g_textMakerKey, token)) {
        Tfparse_ReportExpected(reader, g_textMakerError, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    for (i = 0; i < 8; ++i) {
        if (Tfparse_PeekToken(reader, token, sizeof(token)) &&
            !memcmp(token, g_textMakerEnd, sizeof(g_textMakerEnd)))
            break;
        if (!Tfparse_ReadIntegerToken(reader, token, &value))
            return 0;
        makers[i] = (unsigned short)value;
    }
    if (!Tfparse_ExpectCloseParen(reader))
        return 0;

    if (Tfparse_PeekToken(reader, token, sizeof(token)) &&
        !memcmp(token, g_textEquivalencePeek, sizeof(g_textEquivalencePeek))) {
        if (!Tfparse_ExpectToken(reader, g_textEquivalenceKey, token)) {
            Tfparse_ReportExpected(reader, g_textEquivalenceError, token);
            return 0;
        }
        if (!Tfparse_ExpectOpenParen(reader))
            return 0;
        if (!Tfparse_ReadIntegerToken(reader, token, &value))
            return 0;
        *equivalence = (unsigned short)value;
        if (!Tfparse_ExpectCloseParen(reader))
            return 0;
    }

    if (Tfparse_PeekToken(reader, token, sizeof(token)) &&
        !memcmp(token, g_textTechLevelPeek, sizeof(g_textTechLevelPeek))) {
        if (!Tfparse_ExpectToken(reader, g_textTechLevelKey, token)) {
            Tfparse_ReportExpected(reader, g_textTechLevelError, token);
            return 0;
        }
        if (!Tfparse_ExpectOpenParen(reader))
            return 0;
        if (!Tfparse_ReadIntegerToken(reader, token, &value))
            return 0;
        *techLevel = (unsigned char)value;
        if (*techLevel > 100) {
            g_errorFile = g_textRequirementsFile;
            g_errorLine = 365;
            Game_Error(2, g_textTechLevelRange, *techLevel);
        }
        if (!Tfparse_ExpectCloseParen(reader))
            return 0;
    }

    return Tfparse_ExpectCloseBrace(reader) != 0;
}


#include "game_report.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x4930. Descriptive name and
// fastcall C linkage are reconstruction choices, not recovered symbols.
// The caller at RVA 0x3b709 supplies reader/keywordRead in ECX/EDX and
// two int destinations on the stack. The callee returns with RET 8.
extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
// RVA 0x57aa0 truncates names at 63 bytes and searches the defense-name
// table at RVA 0x32fe70, returning -1 if absent. Original name unknown.
int __fastcall Textfile_FindDefense(char *);
extern const char g_textVulnerabilityKey[];
extern const char g_textVulnerabilityError[];
extern const char g_textDefenseSymbolExpected[];
extern const char g_textVulnerabilityFile[];
extern const char g_textDefenseNotFound[];
extern const char g_textDefenseStrengthExpected[];
}

extern "C" unsigned __fastcall Textfile_ParseVulnerability(
    TextReader *reader, int keywordRead, int *defense, int *strength) {
    char token[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, g_textVulnerabilityKey, token)) {
        Tfparse_ReportExpected(reader, g_textVulnerabilityError, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, g_textDefenseSymbolExpected, token);
        return 0;
    }
    *defense = Textfile_FindDefense(token);
    if (*defense == -1) {
        g_reportFile = g_textVulnerabilityFile;
        g_reportLine = 452;
        Game_Report(1, g_textDefenseNotFound, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, strength)) {
        Tfparse_ReportExpected(reader, g_textDefenseStrengthExpected, token);
        return 0;
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}

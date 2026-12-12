// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5bbf0, 0x5bfc4) (980 bytes).
// Tfweapon.c damage/vulnerability table parser (called from RVA 0x5bfd0 at 0x5bfe2).
// Target profile: vc42-squad (VC 4.2 CL.EXE 10.20.6166, /nologo /c /Gy /MD /Gr /G5 /O2 /Oy-).

#include <ctype.h>
#include <string.h>

#include "game_report.h"
#include "retail_strings.h"
#include "text_reader.h"
#include "tfparse.h"

extern "C" {
// Claimed Tfparse helpers
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int bufferSize);         // RVA 0x46f90
unsigned __fastcall Tfparse_ExpectEmptyParens(TextReader *reader);                              // RVA 0x47ab0
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);   // RVA 0x487c0
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int bufferSize);   // RVA 0x48820
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);                                // RVA 0x48a50
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);                  // RVA 0x4a2e0

// Bound Tfparse error location globals
extern const char *g_tfparseErrorFile; // RVA 0x332fb8
extern int g_tfparseErrorLine;         // RVA 0x332fb4

// Claimed / bound / proposed Damage helpers
int __fastcall provisional_sub_57570(int offense);                                             // RVA 0x57570 (claimed as @provisional_sub_57570@4)
int __fastcall provisional_sub_575c0(
    const char *name,
    int defaultDamage,
    int defaultDeviation,
    int defaultCriticalHit);                                                                    // RVA 0x575c0 (claimed as @provisional_sub_575c0@16)
void __fastcall Damage_SetEntry(
    int defense,
    int offense,
    int damage,
    int deviation,
    int criticalHit);                                                                           // RVA 0x57720
void __fastcall Damage_SetOffenseGroupEntry(
    int defense,
    int offenseGroup,
    int damage,
    int deviation,
    int criticalHit);                                                                           // RVA 0x57830 (unbound)
int __fastcall Damage_ParseOffenseCode(const char *code);                                       // RVA 0x57a20

// Retail source path copies in .data (bound without leading underscore; COFF C-linkage aliases proposed)
extern const char retail_source_path_001df520[]; // RVA 0x1df520: "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"
extern const char retail_source_path_001df568[]; // RVA 0x1df568: "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"
extern const char retail_source_path_001df5b0[]; // RVA 0x1df5b0: "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"
extern const char retail_source_path_001df5fc[]; // RVA 0x1df5fc: "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"
extern const char retail_source_path_001df648[]; // RVA 0x1df648: "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c"

// Proposed bindings for Tfweapon.c keyword and diagnostic strings in .data
extern const char g_tfweaponDeclareOffensesKeyword[];     // RVA 0x1df4f4: "DeclareOffenses"
extern const char g_tfweaponOffensesCloseBrace[];         // RVA 0x1df504: "}"
extern const char g_tfweaponDefineVulnerabilityKeyword[]; // RVA 0x1df508: "DefineVulnerability"
extern const char g_tfweaponVulnerabilityCloseBrace[];    // RVA 0x1df51c: "}"
extern const char g_tfweaponExpectingDamageFmt[];         // RVA 0x1df548: "Expecting damage, but got %s"
extern const char g_tfweaponExpectingDeviationFmt[];      // RVA 0x1df590: "Expecting deviation, but got %s"
extern const char g_tfweaponExpectingCriticalHitFmt[];    // RVA 0x1df5d8: "Expecting criticalhit, but got %s"
extern const char g_tfweaponBadOffenseForDefenseFmt[];    // RVA 0x1df624: "Bad offense [%s] for defense [%s]"
extern const char g_tfweaponInvalidFunctionFmt[];         // RVA 0x1df670: "Invalid function [%s]"

unsigned __fastcall Tfweapon_ParseDamageTable(TextReader *reader)
{
    int defense;
    int damage;
    int deviation;
    int criticalHit;
    int defaultDamage;
    int defaultDeviation;
    int defaultCriticalHit;
    char token[64];
    char offenseToken[64];
    char defenseName[64];

    while (Tfparse_ReadToken(reader, token, sizeof(token))) {
        if (memcmp(token, DR_STR(g_tfweaponDeclareOffensesKeyword, "DeclareOffenses"), 16) == 0) {
            if (!Tfparse_ExpectEmptyParens(reader)) {
                return 0;
            }
            if (!Tfparse_ExpectOpenBrace(reader)) {
                return 0;
            }
            while (Tfparse_ReadToken(reader, token, sizeof(token))) {
                if (memcmp(token, DR_STR(g_tfweaponOffensesCloseBrace, "}"), 2) == 0) {
                    break;
                }
                provisional_sub_57570(Damage_ParseOffenseCode(token));
            }
        } else if (memcmp(token, DR_STR(g_tfweaponDefineVulnerabilityKeyword, "DefineVulnerability"), 20) == 0) {
            if (!Tfparse_ExpectOpenParen(reader)) {
                return 0;
            }
            if (!Tfparse_ReadStringToken(reader, defenseName, sizeof(defenseName))) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, token, &defaultDamage)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, token, &defaultDeviation)) {
                return 0;
            }
            if (!Tfparse_ReadIntegerToken(reader, token, &defaultCriticalHit)) {
                return 0;
            }
            if (!Tfparse_ExpectCloseParen(reader)) {
                return 0;
            }
            defense = provisional_sub_575c0(
                defenseName,
                defaultDamage,
                defaultDeviation,
                defaultCriticalHit);
            if (!Tfparse_ExpectOpenBrace(reader)) {
                return 0;
            }
            while (Tfparse_ReadToken(reader, offenseToken, sizeof(offenseToken))) {
                if (memcmp(offenseToken, DR_STR(g_tfweaponVulnerabilityCloseBrace, "}"), 2) == 0) {
                    break;
                }
                if (!Tfparse_ReadIntegerToken(reader, token, &damage)) {
                    g_reportFile = DR_STR(retail_source_path_001df520, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
                    g_reportLine = 139;
                    Game_Report(1, DR_STR(g_tfweaponExpectingDamageFmt, "Expecting damage, but got %s"), token);
                    return 0;
                }
                if (!Tfparse_ReadIntegerToken(reader, token, &deviation)) {
                    g_reportFile = DR_STR(retail_source_path_001df568, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
                    g_reportLine = 144;
                    Game_Report(1, DR_STR(g_tfweaponExpectingDeviationFmt, "Expecting deviation, but got %s"), token);
                    return 0;
                }
                if (!Tfparse_ReadIntegerToken(reader, token, &criticalHit)) {
                    g_reportFile = DR_STR(retail_source_path_001df5b0, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
                    g_reportLine = 149;
                    Game_Report(1, DR_STR(g_tfweaponExpectingCriticalHitFmt, "Expecting criticalhit, but got %s"), token);
                    return 0;
                }
                if (strlen(offenseToken) < 1 || strlen(offenseToken) > 2) {
                    g_reportFile = DR_STR(retail_source_path_001df5fc, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
                    g_reportLine = 154;
                    Game_Report(
                        1,
                        DR_STR(g_tfweaponBadOffenseForDefenseFmt, "Bad offense [%s] for defense [%s]"),
                        offenseToken,
                        defenseName);
                    return 0;
                }
                if (strlen(offenseToken) == 1) {
                    int offenseGroup = toupper((unsigned char)offenseToken[0]) - 'A';
                    Damage_SetOffenseGroupEntry(
                        defense,
                        offenseGroup,
                        damage,
                        deviation,
                        criticalHit);
                } else {
                    int offense = Damage_ParseOffenseCode(offenseToken);
                    Damage_SetEntry(
                        defense,
                        offense,
                        damage,
                        deviation,
                        criticalHit);
                }
            }
        } else {
            g_tfparseErrorFile = DR_STR(retail_source_path_001df648, "D:\\Dev\\Projects\\DarkReign\\Tfweapon.c");
            g_tfparseErrorLine = 169;
            Tfparse_ReportError(
                reader,
                DR_STR(g_tfweaponInvalidFunctionFmt, "Invalid function [%s]"),
                token);
        }
    }

    return 1;
}
}

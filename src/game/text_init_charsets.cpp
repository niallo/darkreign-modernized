// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x70ac0, 0x70bbb) (251 bytes).
// Queue symbol provenance: @sub_70ac0@0 (semantic name: @EditBox_InitCharSets@0).
// Resides at the start of the EditBox translation unit (0x70ac0..0x71329).
// Called from 0xe1fc (src/tactics_init_base.cpp) with no arguments and no return value used.

#include "retail_strings.h"

extern "C" {

char *__fastcall Text_LookUp(const char *key, int reportMissing, const char *fallback);

// Existing bound EditBox charset pointers (.data BSS RVAs 0x3275c0..0x3275e4).
extern char *g_editColonChars;  // RVA 0x3275c0
extern char *g_editSpaceChars;  // RVA 0x3275c4
extern char *g_editDotChars;    // RVA 0x3275c8
extern char *g_editHexChars;    // RVA 0x3275cc
extern char *g_editSlashChars;  // RVA 0x3275d0
extern char *g_editUpperChars;  // RVA 0x3275d4
extern char *g_editDigitChars;  // RVA 0x3275d8
extern char *g_editPunctChars;  // RVA 0x3275dc
extern char *g_editDelimChars;  // RVA 0x3275e0
extern char *g_editLowerChars;  // RVA 0x3275e4

// Retail .data string literals for EditBox charset lookup keys and fallback defaults.
extern const char g_editDigitDefault[];  // RVA 0x1e6c24 ("0123456789")
extern const char g_editDigitKey[];      // RVA 0x1e6c30 ("EditDigit")
extern const char g_editSpaceDefault[];  // RVA 0x1e6c3c (" ")
extern const char g_editSpaceKey[];      // RVA 0x1e6c40 ("EditSpace")
extern const char g_editDotDefault[];    // RVA 0x1e6c4c (".")
extern const char g_editDotKey[];        // RVA 0x1e6c50 ("EditDot")
extern const char g_editPunctDefault[];  // RVA 0x1e6c58 (".,;:<>?!@#$%^&*()-='\"[]{}|\\/")
extern const char g_editPunctKey[];      // RVA 0x1e6c78 ("EditPunct")
extern const char g_editHexDefault[];    // RVA 0x1e6c84 ("012345789ABCDEF")
extern const char g_editHexKey[];        // RVA 0x1e6c94 ("EditHex")
extern const char g_editLowerDefault[];  // RVA 0x1e6c9c ("abcdefghijklmnopqrstuvwxyz")
extern const char g_editLowerKey[];      // RVA 0x1e6cb8 ("EditLower")
extern const char g_editUpperDefault[];  // RVA 0x1e6cc4 ("ABCDEFGHIJKLMNOPQRSTUVWXYZ")
extern const char g_editUpperKey[];      // RVA 0x1e6ce0 ("EditUpper")
extern const char g_editDelimDefault[];  // RVA 0x1e6cec (" .,;:/\\")
extern const char g_editDelimKey[];      // RVA 0x1e6cf4 ("EditDelim")
extern const char g_editSlashDefault[];  // RVA 0x1e6d00 ("\\")
extern const char g_editSlashKey[];      // RVA 0x1e6d04 ("EditSlash")
extern const char g_editColonDefault[];  // RVA 0x1e6d10 (":")
extern const char g_editColonKey[];      // RVA 0x1e6d14 ("EditColon")

void __fastcall EditBox_InitCharSets(void)
{
    g_editDigitChars = Text_LookUp(
        DR_STR(g_editDigitKey, "EditDigit"),
        1,
        DR_STR(g_editDigitDefault, "0123456789"));
    g_editSpaceChars = Text_LookUp(
        DR_STR(g_editSpaceKey, "EditSpace"),
        1,
        DR_STR(g_editSpaceDefault, " "));
    g_editDotChars = Text_LookUp(
        DR_STR(g_editDotKey, "EditDot"),
        1,
        DR_STR(g_editDotDefault, "."));
    g_editPunctChars = Text_LookUp(
        DR_STR(g_editPunctKey, "EditPunct"),
        1,
        DR_STR(g_editPunctDefault, ".,;:<>?!@#$%^&*()-='\"[]{}|\\/"));
    g_editHexChars = Text_LookUp(
        DR_STR(g_editHexKey, "EditHex"),
        1,
        DR_STR(g_editHexDefault, "012345789ABCDEF"));
    g_editLowerChars = Text_LookUp(
        DR_STR(g_editLowerKey, "EditLower"),
        1,
        DR_STR(g_editLowerDefault, "abcdefghijklmnopqrstuvwxyz"));
    g_editUpperChars = Text_LookUp(
        DR_STR(g_editUpperKey, "EditUpper"),
        1,
        DR_STR(g_editUpperDefault, "ABCDEFGHIJKLMNOPQRSTUVWXYZ"));
    g_editDelimChars = Text_LookUp(
        DR_STR(g_editDelimKey, "EditDelim"),
        1,
        DR_STR(g_editDelimDefault, " .,;:/\\"));
    g_editSlashChars = Text_LookUp(
        DR_STR(g_editSlashKey, "EditSlash"),
        1,
        DR_STR(g_editSlashDefault, "\\"));
    g_editColonChars = Text_LookUp(
        DR_STR(g_editColonKey, "EditColon"),
        1,
        DR_STR(g_editColonDefault, ":"));
}

}

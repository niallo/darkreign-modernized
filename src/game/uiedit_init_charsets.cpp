// Independent reconstruction of decoded GOG 2.1.0.46 DKREIGN.EXE
// RVA 0x1a33c0..0x1a34bb (251 bytes): _UiEdit_InitCharSets (__cdecl).
// Initializes the UiEdit character-set lookup pointers via @Text_LookUp@12
// (RVA 0x40f60). Called from TiWindow::TiWindow at RVA 0x1afe88.
#include "retail_strings.h"

extern "C" {
extern const char g_uiEditDigitFallback[]; // RVA 0x2127d0
extern const char g_uiEditDigitKey[];      // RVA 0x2127dc
extern const char g_uiEditSpaceFallback[]; // RVA 0x2127e8
extern const char g_uiEditSpaceKey[];      // RVA 0x2127ec
extern const char g_uiEditDotFallback[];   // RVA 0x2127f8
extern const char g_uiEditDotKey[];        // RVA 0x2127fc
extern const char g_uiEditPunctFallback[]; // RVA 0x212804
extern const char g_uiEditPunctKey[];      // RVA 0x212824
extern const char g_uiEditHexFallback[];   // RVA 0x212830
extern const char g_uiEditHexKey[];        // RVA 0x212840
extern const char g_uiEditLowerFallback[]; // RVA 0x212848
extern const char g_uiEditLowerKey[];      // RVA 0x212864
extern const char g_uiEditUpperFallback[]; // RVA 0x212870
extern const char g_uiEditUpperKey[];      // RVA 0x21288c
extern const char g_uiEditDelimFallback[]; // RVA 0x212898
extern const char g_uiEditDelimKey[];      // RVA 0x2128a0
extern const char g_uiEditSlashFallback[]; // RVA 0x2128ac
extern const char g_uiEditSlashKey[];      // RVA 0x2128b0
extern const char g_uiEditColonFallback[]; // RVA 0x2128bc
extern const char g_uiEditColonKey[];      // RVA 0x2128c0

extern const char *g_uiEditDigitChars; // RVA 0x317540
extern const char *g_uiEditSpaceChars; // RVA 0x317650
extern const char *g_uiEditDotChars;   // RVA 0x317544
extern const char *g_uiEditPunctChars; // RVA 0x31752c
extern const char *g_uiEditHexChars;   // RVA 0x317548
extern const char *g_uiEditLowerChars; // RVA 0x317528
extern const char *g_uiEditUpperChars; // RVA 0x317530
extern const char *g_uiEditDelimChars; // RVA 0x317534
extern const char *g_uiEditSlashChars; // RVA 0x317538
extern const char *g_uiEditColonChars; // RVA 0x31753c

const char *__fastcall Text_LookUp(const char *key, int reportMissing, const char *fallback); // RVA 0x40f60
}

extern "C" void __cdecl UiEdit_InitCharSets(void) {
    g_uiEditDigitChars = Text_LookUp(
        DR_STR(g_uiEditDigitKey, "EditDigit"),
        1,
        DR_STR(g_uiEditDigitFallback, "0123456789"));
    g_uiEditSpaceChars = Text_LookUp(
        DR_STR(g_uiEditSpaceKey, "EditSpace"),
        1,
        DR_STR(g_uiEditSpaceFallback, " "));
    g_uiEditDotChars = Text_LookUp(
        DR_STR(g_uiEditDotKey, "EditDot"),
        1,
        DR_STR(g_uiEditDotFallback, "."));
    g_uiEditPunctChars = Text_LookUp(
        DR_STR(g_uiEditPunctKey, "EditPunct"),
        1,
        DR_STR(g_uiEditPunctFallback, ".,;:<>?!@#$%^&*()-=+_'\"[]{}|\\/"));
    g_uiEditHexChars = Text_LookUp(
        DR_STR(g_uiEditHexKey, "EditHex"),
        1,
        DR_STR(g_uiEditHexFallback, "012345789ABCDEF"));
    g_uiEditLowerChars = Text_LookUp(
        DR_STR(g_uiEditLowerKey, "EditLower"),
        1,
        DR_STR(g_uiEditLowerFallback, "abcdefghijklmnopqrstuvwxyz"));
    g_uiEditUpperChars = Text_LookUp(
        DR_STR(g_uiEditUpperKey, "EditUpper"),
        1,
        DR_STR(g_uiEditUpperFallback, "ABCDEFGHIJKLMNOPQRSTUVWXYZ"));
    g_uiEditDelimChars = Text_LookUp(
        DR_STR(g_uiEditDelimKey, "EditDelim"),
        1,
        DR_STR(g_uiEditDelimFallback, " .,;:/\\"));
    g_uiEditSlashChars = Text_LookUp(
        DR_STR(g_uiEditSlashKey, "EditSlash"),
        1,
        DR_STR(g_uiEditSlashFallback, "\\"));
    g_uiEditColonChars = Text_LookUp(
        DR_STR(g_uiEditColonKey, "EditColon"),
        1,
        DR_STR(g_uiEditColonFallback, ":"));
}

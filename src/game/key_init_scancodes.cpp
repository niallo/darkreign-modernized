#include <stdio.h>
#include <string.h>
#include "retail_strings.h"

extern "C" {
extern unsigned char g_keyNormalMap[184];
extern unsigned char g_keyShiftMap[184];
extern char g_keyScanCodeFormat[];
extern char g_keyShiftScanCodeFormat[];

const unsigned char *__fastcall Text_LookUp(const char *key, int reportMissing, const char *fallback);

// Retail RVA 0x24e50 (size 58 bytes, inline helper emitted out-of-line by VC4.2)
static inline unsigned char __fastcall Key_LookupScanCode(int scanCode, unsigned char defaultChar) {
    char keyName[50];
    char fallback[2];
    fallback[0] = static_cast<char>(defaultChar);
    fallback[1] = '\0';
    sprintf(keyName, DR_STR(g_keyScanCodeFormat, "ScanCode%d"), scanCode);
    return *Text_LookUp(keyName, 1, fallback);
}

// Retail RVA 0x24e90 (size 58 bytes, inline helper emitted out-of-line by VC4.2)
static inline unsigned char __fastcall Key_LookupShiftScanCode(int scanCode, unsigned char defaultChar) {
    char keyName[50];
    char fallback[2];
    fallback[0] = static_cast<char>(defaultChar);
    fallback[1] = '\0';
    sprintf(keyName, DR_STR(g_keyShiftScanCodeFormat, "ShiftScanCode%d"), scanCode);
    return *Text_LookUp(keyName, 1, fallback);
}
}

// Retail RVA 0x23fa0 (queue symbol @sub_23fa0@0, size 3755 bytes)
extern "C" void __fastcall Key_InitScanCodeTable() {
    memset(g_keyNormalMap, 0, sizeof(g_keyNormalMap));
    g_keyNormalMap[0x02] = Key_LookupScanCode(0x02, '1');
    g_keyNormalMap[0x03] = Key_LookupScanCode(0x03, '2');
    g_keyNormalMap[0x04] = Key_LookupScanCode(0x04, '3');
    g_keyNormalMap[0x05] = Key_LookupScanCode(0x05, '4');
    g_keyNormalMap[0x06] = Key_LookupScanCode(0x06, '5');
    g_keyNormalMap[0x07] = Key_LookupScanCode(0x07, '6');
    g_keyNormalMap[0x08] = Key_LookupScanCode(0x08, '7');
    g_keyNormalMap[0x09] = Key_LookupScanCode(0x09, '8');
    g_keyNormalMap[0x0a] = Key_LookupScanCode(0x0a, '9');
    g_keyNormalMap[0x0b] = Key_LookupScanCode(0x0b, '0');
    g_keyNormalMap[0x0c] = Key_LookupScanCode(0x0c, '-');
    g_keyNormalMap[0x0d] = Key_LookupScanCode(0x0d, '=');
    g_keyNormalMap[0x10] = Key_LookupScanCode(0x10, 'q');
    g_keyNormalMap[0x11] = Key_LookupScanCode(0x11, 'w');
    g_keyNormalMap[0x12] = Key_LookupScanCode(0x12, 'e');
    g_keyNormalMap[0x13] = Key_LookupScanCode(0x13, 'r');
    g_keyNormalMap[0x14] = Key_LookupScanCode(0x14, 't');
    g_keyNormalMap[0x15] = Key_LookupScanCode(0x15, 'y');
    g_keyNormalMap[0x16] = Key_LookupScanCode(0x16, 'u');
    g_keyNormalMap[0x17] = Key_LookupScanCode(0x17, 'i');
    g_keyNormalMap[0x18] = Key_LookupScanCode(0x18, 'o');
    g_keyNormalMap[0x19] = Key_LookupScanCode(0x19, 'p');
    g_keyNormalMap[0x1a] = Key_LookupScanCode(0x1a, '[');
    g_keyNormalMap[0x1b] = Key_LookupScanCode(0x1b, ']');
    g_keyNormalMap[0x1e] = Key_LookupScanCode(0x1e, 'a');
    g_keyNormalMap[0x1f] = Key_LookupScanCode(0x1f, 's');
    g_keyNormalMap[0x20] = Key_LookupScanCode(0x20, 'd');
    g_keyNormalMap[0x21] = Key_LookupScanCode(0x21, 'f');
    g_keyNormalMap[0x22] = Key_LookupScanCode(0x22, 'g');
    g_keyNormalMap[0x23] = Key_LookupScanCode(0x23, 'h');
    g_keyNormalMap[0x24] = Key_LookupScanCode(0x24, 'j');
    g_keyNormalMap[0x25] = Key_LookupScanCode(0x25, 'k');
    g_keyNormalMap[0x26] = Key_LookupScanCode(0x26, 'l');
    g_keyNormalMap[0x27] = Key_LookupScanCode(0x27, ';');
    g_keyNormalMap[0x28] = Key_LookupScanCode(0x28, '\'');
    g_keyNormalMap[0x29] = Key_LookupScanCode(0x29, '`');
    g_keyNormalMap[0x2b] = Key_LookupScanCode(0x2b, '\\');
    g_keyNormalMap[0x2c] = Key_LookupScanCode(0x2c, 'z');
    g_keyNormalMap[0x2d] = Key_LookupScanCode(0x2d, 'x');
    g_keyNormalMap[0x2e] = Key_LookupScanCode(0x2e, 'c');
    g_keyNormalMap[0x2f] = Key_LookupScanCode(0x2f, 'v');
    g_keyNormalMap[0x30] = Key_LookupScanCode(0x30, 'b');
    g_keyNormalMap[0x31] = Key_LookupScanCode(0x31, 'n');
    g_keyNormalMap[0x32] = Key_LookupScanCode(0x32, 'm');
    g_keyNormalMap[0x33] = Key_LookupScanCode(0x33, ',');
    g_keyNormalMap[0x34] = Key_LookupScanCode(0x34, '.');
    g_keyNormalMap[0x35] = Key_LookupScanCode(0x35, '/');
    g_keyNormalMap[0x37] = Key_LookupScanCode(0x37, '*');
    g_keyNormalMap[0x39] = Key_LookupScanCode(0x39, ' ');
    g_keyNormalMap[0x4a] = Key_LookupScanCode(0x4a, '-');
    g_keyNormalMap[0x4e] = Key_LookupScanCode(0x4e, '+');
    g_keyNormalMap[0x1c] = Key_LookupScanCode(0x1c, '\r');
    g_keyNormalMap[0x9c] = Key_LookupScanCode(0x9c, '\r');
    g_keyNormalMap[0x53] = Key_LookupScanCode(0x53, '\b');
    g_keyNormalMap[0x0e] = Key_LookupScanCode(0x0e, '\b');
    g_keyNormalMap[0x0f] = Key_LookupScanCode(0x0f, '\t');
    g_keyNormalMap[0x01] = Key_LookupScanCode(0x01, 0x1b);

    memset(g_keyShiftMap, 0, sizeof(g_keyShiftMap));
    g_keyShiftMap[0x02] = Key_LookupShiftScanCode(0x02, '!');
    g_keyShiftMap[0x03] = Key_LookupShiftScanCode(0x03, '@');
    g_keyShiftMap[0x04] = Key_LookupShiftScanCode(0x04, '#');
    g_keyShiftMap[0x05] = Key_LookupShiftScanCode(0x05, '$');
    g_keyShiftMap[0x06] = Key_LookupShiftScanCode(0x06, '%');
    g_keyShiftMap[0x07] = Key_LookupShiftScanCode(0x07, '^');
    g_keyShiftMap[0x08] = Key_LookupShiftScanCode(0x08, '&');
    g_keyShiftMap[0x09] = Key_LookupShiftScanCode(0x09, '*');
    g_keyShiftMap[0x0a] = Key_LookupShiftScanCode(0x0a, '(');
    g_keyShiftMap[0x0b] = Key_LookupShiftScanCode(0x0b, ')');
    g_keyShiftMap[0x0c] = Key_LookupShiftScanCode(0x0c, '_');
    g_keyShiftMap[0x0d] = Key_LookupShiftScanCode(0x0d, '+');
    g_keyShiftMap[0x10] = Key_LookupShiftScanCode(0x10, 'Q');
    g_keyShiftMap[0x11] = Key_LookupShiftScanCode(0x11, 'W');
    g_keyShiftMap[0x12] = Key_LookupShiftScanCode(0x12, 'E');
    g_keyShiftMap[0x13] = Key_LookupShiftScanCode(0x13, 'R');
    g_keyShiftMap[0x14] = Key_LookupShiftScanCode(0x14, 'T');
    g_keyShiftMap[0x15] = Key_LookupShiftScanCode(0x15, 'Y');
    g_keyShiftMap[0x16] = Key_LookupShiftScanCode(0x16, 'U');
    g_keyShiftMap[0x17] = Key_LookupShiftScanCode(0x17, 'I');
    g_keyShiftMap[0x18] = Key_LookupShiftScanCode(0x18, 'O');
    g_keyShiftMap[0x19] = Key_LookupShiftScanCode(0x19, 'P');
    g_keyShiftMap[0x1a] = Key_LookupShiftScanCode(0x1a, '{');
    g_keyShiftMap[0x1b] = Key_LookupShiftScanCode(0x1b, '}');
    g_keyShiftMap[0x1e] = Key_LookupShiftScanCode(0x1e, 'A');
    g_keyShiftMap[0x1f] = Key_LookupShiftScanCode(0x1f, 'S');
    g_keyShiftMap[0x20] = Key_LookupShiftScanCode(0x20, 'D');
    g_keyShiftMap[0x21] = Key_LookupShiftScanCode(0x21, 'F');
    g_keyShiftMap[0x22] = Key_LookupShiftScanCode(0x22, 'G');
    g_keyShiftMap[0x23] = Key_LookupShiftScanCode(0x23, 'H');
    g_keyShiftMap[0x24] = Key_LookupShiftScanCode(0x24, 'J');
    g_keyShiftMap[0x25] = Key_LookupShiftScanCode(0x25, 'K');
    g_keyShiftMap[0x26] = Key_LookupShiftScanCode(0x26, 'L');
    g_keyShiftMap[0x27] = Key_LookupShiftScanCode(0x27, ':');
    g_keyShiftMap[0x28] = Key_LookupShiftScanCode(0x28, '"');
    g_keyShiftMap[0x29] = Key_LookupShiftScanCode(0x29, '~');
    g_keyShiftMap[0x2b] = Key_LookupShiftScanCode(0x2b, '|');
    g_keyShiftMap[0x2c] = Key_LookupShiftScanCode(0x2c, 'Z');
    g_keyShiftMap[0x2d] = Key_LookupShiftScanCode(0x2d, 'X');
    g_keyShiftMap[0x2e] = Key_LookupShiftScanCode(0x2e, 'C');
    g_keyShiftMap[0x2f] = Key_LookupShiftScanCode(0x2f, 'V');
    g_keyShiftMap[0x30] = Key_LookupShiftScanCode(0x30, 'B');
    g_keyShiftMap[0x31] = Key_LookupShiftScanCode(0x31, 'N');
    g_keyShiftMap[0x32] = Key_LookupShiftScanCode(0x32, 'M');
    g_keyShiftMap[0x33] = Key_LookupShiftScanCode(0x33, '<');
    g_keyShiftMap[0x34] = Key_LookupShiftScanCode(0x34, '>');
    g_keyShiftMap[0x35] = Key_LookupShiftScanCode(0x35, '?');
    g_keyShiftMap[0x37] = Key_LookupShiftScanCode(0x37, '*');
    g_keyShiftMap[0x39] = Key_LookupShiftScanCode(0x39, ' ');
    g_keyShiftMap[0x4a] = Key_LookupShiftScanCode(0x4a, '-');
    g_keyShiftMap[0x4e] = Key_LookupShiftScanCode(0x4e, '+');
    g_keyShiftMap[0x1c] = Key_LookupShiftScanCode(0x1c, '\r');
    g_keyShiftMap[0x9c] = Key_LookupShiftScanCode(0x9c, '\r');
    g_keyShiftMap[0x53] = Key_LookupShiftScanCode(0x53, '\b');
    g_keyShiftMap[0x0e] = Key_LookupShiftScanCode(0x0e, '\b');
    g_keyShiftMap[0x0f] = Key_LookupShiftScanCode(0x0f, '\t');
    g_keyShiftMap[0x01] = Key_LookupShiftScanCode(0x01, 0x1b);
}

#include <ctype.h>
#include <string.h>

// Provenance: decoded GOG 2.1.0.46 DKREIGN.EXE [0xab330, 0xab3b3),
// queue symbol provisional_sub_ab330, str.cpp neighborhood.
// Case-insensitively scans text for the (*occurrence)-th occurrence of
// targetChar, updating *occurrence with the total matches seen and returning
// the matching index (or 0 if the requested occurrence was not reached).
extern "C" unsigned __fastcall String_FindCharNoCase(
    const char *text,
    unsigned char targetChar,
    unsigned *occurrence
) {
    unsigned length = strlen(text);
    unsigned index = 0;
    unsigned foundIndex = 0;
    unsigned count = 0;

    for (; index < length; ++index) {
        if ((unsigned char)text[index] == tolower(targetChar) ||
            (unsigned char)text[index] == toupper(targetChar)) {
            ++count;
            if (*occurrence == count) {
                foundIndex = index;
                break;
            }
        }
    }

    *occurrence = count;
    return foundIndex;
}

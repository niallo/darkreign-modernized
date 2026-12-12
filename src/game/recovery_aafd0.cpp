#include <ctype.h>
#include <string.h>

// Provisional identity: decoded GOG 2.1.0.46 RVA 0xaafd0 (size 160 bytes, queue provisional_sub_aafd0).
extern "C" void __fastcall String_Pad(char *text, unsigned width, unsigned char side, unsigned char padChar) {
    unsigned length = strlen(text);
    if (width < length)
        return;
    if (toupper(side) == 'L') {
        width -= length;
        memmove(&text[width], text, length + 1);
        memset(text, padChar, width);
    } else {
        memset(text + length, padChar, width - length);
        text[width] = '\0';
    }
}

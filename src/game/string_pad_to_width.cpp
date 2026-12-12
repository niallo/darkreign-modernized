// RVA 0xab3c0 (128 B), profile vc42-squad (queue symbol: provisional_sub_ab3c0).
// Truncates and pads a string buffer to a fixed width with spaces.

#include <ctype.h>
#include <string.h>

extern "C" void __fastcall String_PadToWidth(char *text, unsigned int width) {
    text[width] = '\0';
    unsigned int len = strlen(text);
    if (len <= width) {
        if (toupper('R') == 'L') {
            memmove(text + (width - len), text, len + 1);
            memset(text, ' ', width - len);
        } else {
            memset(text + len, ' ', width - len);
            text[width] = '\0';
        }
    }
}

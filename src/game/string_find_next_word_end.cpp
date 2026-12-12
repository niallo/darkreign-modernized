#include <string.h>

// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE RVA 0xaa970 (178 B)
// Queue symbol: provisional_sub_aa970
extern "C" unsigned int __fastcall String_FindNextWordEnd(const char *text, unsigned int index) {
    int done = 0;
    int foundWord;
    unsigned int pos = index;
    unsigned int maxIndex = strlen(text) - 1;
    if (index > maxIndex) {
        index = maxIndex;
    }
    while (!done) {
        unsigned char ch = (unsigned char)text[pos];
        if (ch == '\0') {
            pos = index - 1;
            done = 1;
            foundWord = 0;
        }
        if ((ch > '/' && ch < ':') || (ch > '@' && ch < '[') || (ch > '`' && ch < '{')) {
            done = 1;
            foundWord = 1;
        } else if (!done) {
            ++pos;
        }
    }

    done = 0;
    if (foundWord) {
        while (!done) {
            unsigned char ch = (unsigned char)text[pos];
            if (ch == '\0') {
                done = 1;
                --pos;
            }
            if (!((ch > '/' && ch < ':') || (ch > '@' && ch < '[') || (ch > '`' && ch < '{'))) {
                done = 1;
            }
            if (!done) {
                ++pos;
            }
        }
    }

    return pos;
}

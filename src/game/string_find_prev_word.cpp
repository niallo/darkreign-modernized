#include <string.h>

// Retail RVA 0xaaa30 (167 B), queue symbol provisional_sub_aaa30.
// Scans backward from `pos` in `str` to find the previous word boundary.
unsigned int __fastcall String_FindPrevWord(const char* str, unsigned int startPos)
{
    unsigned int pos = startPos;
    unsigned int maxIndex = strlen(str) - 1;
    int done;
    int foundWord;

    if (startPos >= maxIndex) {
        startPos = maxIndex;
    }

    done = 0;

    do {
        unsigned char ch = (unsigned char)str[pos];
        if (pos == 0) {
            pos = startPos;
            done = 1;
            foundWord = 0;
        }
        if ((ch > '/' && ch < ':') ||
            (ch > '@' && ch < '[') ||
            (ch > '`' && ch < '{')) {
            done = 1;
            foundWord = 1;
        }
        if (!done) {
            pos--;
        }
    } while (!done);

    done = 0;
    if (foundWord) {
        do {
            unsigned char ch = (unsigned char)str[pos];
            if (pos == 0) {
                done = 1;
            }
            if (!((ch > '/' && ch < ':') ||
                  (ch > '@' && ch < '[') ||
                  (ch > '`' && ch < '{'))) {
                done = 1;
            }
            if (!done) {
                pos--;
            }
        } while (!done);
    }

    return pos;
}

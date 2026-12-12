// Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0xaadf0 (86 B).
// Queue provisional symbol: provisional_sub_aadf0.
// Semantic name: String_IsAllWhitespace.

#include <ctype.h>
#include <stdlib.h>

extern "C" int __fastcall String_IsAllWhitespace(const char *text) {
    int index = 0;
    while (text[index] != '\0') {
        int ch = (unsigned char)text[index++];
        int isSpace = (MB_CUR_MAX > 1) ? _isctype(ch, _SPACE) : (_pctype[ch] & _SPACE);
        if (!isSpace) {
            return 0;
        }
    }
    return 1;
}

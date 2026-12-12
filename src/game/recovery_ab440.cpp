#include <ctype.h>
#include <stdlib.h>

/*
 * Retail RVA 0xab440 (105 bytes), queue symbol provisional_sub_ab440.
 * Copies a string while collapsing consecutive whitespace characters into a single space.
 */

extern "C" void __fastcall String_CollapseWhitespace(char *dst, const char *src)
{
    int inWhitespace = 0;

    while (*src != '\0') {
        if (MB_CUR_MAX > 1
                ? _isctype((unsigned char)*src, _SPACE)
                : (_pctype[(unsigned char)*src] & _SPACE)) {
            if (!inWhitespace) {
                *dst++ = ' ';
                inWhitespace = 1;
            }
        } else {
            *dst++ = *src;
            inWhitespace = 0;
        }
        src++;
    }

    *dst = '\0';
}

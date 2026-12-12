#include <ctype.h>
#include <stdlib.h>
#include <string.h>

// GOG 2.1.0.46 DKREIGN.EXE [0xab4b0, 0xab5c0) (272 bytes)
// Queue symbol: @String_TrimSpace@8
// Inlines leading-whitespace trim followed by trailing-whitespace trim.
// Note: the retail trailing-trim pass copies from `source` into `destination`
// again (effective when called in-place with destination == source, as at
// 0x43f51a) and uses `while (index-- >= 0)` starting from `strlen(destination)`.
static inline void String_TrimLeadingSpace(char *destination, const char *source) {
    int found = 0;
    while (!found) {
        if (!*source) {
            *destination = '\0';
            return;
        }
        if (MB_CUR_MAX > 1 ? _isctype((unsigned char)*source, _SPACE)
                          : _pctype[(unsigned char)*source] & _SPACE)
            ++source;
        else
            found = 1;
    }
    strcpy(destination, source);
}

static inline void String_TrimTrailingSpace(char *destination, const char *source) {
    strcpy(destination, source);
    int index = strlen(destination);
    while (index-- >= 0) {
        if (!(MB_CUR_MAX > 1 ? _isctype((unsigned char)destination[index], _SPACE)
                             : _pctype[(unsigned char)destination[index]] & _SPACE)) {
            destination[index + 1] = '\0';
            return;
        }
    }
    *destination = '\0';
}

extern "C" void __fastcall String_TrimSpace(char *destination, const char *source) {
    String_TrimLeadingSpace(destination, source);
    String_TrimTrailingSpace(destination, source);
}

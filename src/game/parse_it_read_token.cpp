#include <ctype.h>

/*
 * Retail span: [0x1fef0, 0x20142) (594 bytes)
 * Queue symbol: @ParseIt_ReadToken@16 (ParseIt_ReadToken)
 *
 * Reads the next token from `buffer` starting at `*offset` (bounded by `length`)
 * into `outToken`, advancing `*offset` past the consumed token.
 *
 * Character classes used by the inlined classifier:
 *   1: identifier/number characters (isalnum(ch), '.', '_')
 *   2: other printable non-CR graphic characters (e.g. '#', '{')
 *   0: whitespace / control characters / '\r'
 *
 * Returns 1 on success, or -1 if `*offset` exceeds `length`.
 */

static inline int classifyTokenChar(char ch) {
    if ((MB_CUR_MAX > 1 ? _isctype(ch, _ALPHA | _DIGIT)
                        : (_pctype[ch] & (_ALPHA | _DIGIT))) ||
        ch == '.' || ch == '_') {
        return 1;
    }
    if (!(MB_CUR_MAX > 1 ? _isctype(ch, _SPACE) : (_pctype[ch] & _SPACE)) &&
        (MB_CUR_MAX > 1 ? _isctype(ch, _PUNCT | _ALPHA | _DIGIT)
                        : (_pctype[ch] & (_PUNCT | _ALPHA | _DIGIT))) &&
        ch != '\r') {
        return 2;
    }
    return 0;
}

extern "C" int __fastcall ParseIt_ReadToken(const char *buffer, int *offset,
                                            int length, char *outToken) {
    char ch = 20;

    while (classifyTokenChar(ch) == 0) {
        ch = buffer[(*offset)++];
        if (*offset > length) {
            return -1;
        }
    }

    if (ch == '#') {
        *outToken++ = ch;
        ch = buffer[(*offset)++];
        if (*offset > length) {
            return -1;
        }
    }

    if (ch == '{') {
        *outToken++ = ch;
        (*offset)++;
        if (*offset > length) {
            return -1;
        }
    } else {
        while (classifyTokenChar(ch) == 1) {
            *outToken++ = ch;
            ch = buffer[(*offset)++];
            if (*offset > length) {
                return -1;
            }
        }
    }

    (*offset)--;
    *outToken = '\0';
    return 1;
}

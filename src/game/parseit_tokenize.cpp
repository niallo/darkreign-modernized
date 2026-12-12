#include <ctype.h>
#include <stdlib.h>

/*
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x1f670, 0x1f951) (737 bytes),
 * @ParseIt_Tokenize@24, belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
 *
 * Splits a normalized statement string `text` into up to N 80-byte token buffers
 * (`tokens`), classifying each token as:
 *   1: integer literal (all digits; parsed via atoi into `tokenInts`)
 *   3: floating-point literal (digits with a single '.'; parsed via atof into `tokenDoubles`)
 *   4: string / identifier / other token
 *
 * Note: Retail evaluates `if (tokenType == 1)` and `if (tokenType == 3)` as two
 * independent if/else statements rather than an if/else-if chain, so for integer
 * tokens `tokenDoubles[*tokenCount]` is written with `(double)tokenInts[*tokenCount]`
 * and then overwritten with `-1.0`. Preserved verbatim for retail equivalence.
 */

typedef char ParseItToken[80];

#define IS_DIGIT(c) (MB_CUR_MAX > 1 ? _isctype((unsigned char)(c), _DIGIT) : (_pctype[(unsigned char)(c)] & _DIGIT))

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

extern "C" void __fastcall ParseIt_Tokenize(const char *text, int *tokenCount,
                                            int *tokenInts,
                                            double *tokenDoubles,
                                            ParseItToken *tokens,
                                            int *tokenTypes) {
    int pos = 0;
    char *dst;
    int tokenType;
    int isNumeric;
    *tokenCount = 0;

    while (text[pos] != '\0') {
        tokenType = 4;
        isNumeric = 0;
        dst = tokens[*tokenCount];

        if (text[pos] == ' ') {
            pos++;
        }

        if (IS_DIGIT((unsigned char)text[pos])) {
            tokenType = 1;
            isNumeric = 1;
        }

        if (text[pos] == '"') {
            *dst++ = text[pos++];
            while (text[pos] != '\0' && text[pos] != '"') {
                *dst++ = text[pos++];
            }
            if (text[pos] == '"') {
                *dst++ = text[pos++];
            }
        } else {
            while (classifyTokenChar(text[pos]) != 0) {
                if (!IS_DIGIT((unsigned char)text[pos]) && text[pos] != '.') {
                    isNumeric = -1;
                    tokenType = 4;
                }
                if (isNumeric != -1) {
                    if (tokenType == 3) {
                        if (text[pos] == '.') {
                            isNumeric = -1;
                            tokenType = 4;
                        }
                    } else if (text[pos] == '.') {
                        tokenType = 3;
                    }
                }
                *dst++ = text[pos++];
            }
        }

        *dst = '\0';

        if (text[pos] != '\0') {
            pos++;
        }

        if (tokenType == 1) {
            tokenInts[*tokenCount] = atoi(tokens[*tokenCount]);
            tokenDoubles[*tokenCount] = (double)tokenInts[*tokenCount];
        } else {
            tokenInts[*tokenCount] = -1;
        }

        if (tokenType == 3) {
            tokenDoubles[*tokenCount] = atof(tokens[*tokenCount]);
        } else {
            tokenDoubles[*tokenCount] = -1.0;
        }

        tokenTypes[*tokenCount] = tokenType;
        (*tokenCount)++;
    }
}

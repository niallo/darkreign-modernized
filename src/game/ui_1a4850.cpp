// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1a4850, 0x1a49a7) (343 bytes)
// Provisional queue symbol: provisional_sub_1a4850
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// UiConfigTree::NextToken() parses the next whitespace/parenthesis-delimited
// token from the buffered config file stream, refilling lineBuf via fgets
// (max 510 bytes) whenever cursor reaches the end of the current line.
// Note: preserves retail behavior on '"' where cursor is not advanced past
// the opening quote before the while (*cursor && *cursor != '"') loop.

#include <ctype.h>
#include <stdio.h>
#include <string.h>

class UiConfigTree {
public:
    char *NextToken();

    int header[2];      // +0x00..+0x07
    int nodeCount;      // +0x08
    void *currentNode;  // +0x0c
    int state[3];       // +0x10..+0x1b
    char *lineBuf;      // +0x1c
    char *cursor;       // +0x20
    char *tokenBuf;     // +0x24
    FILE *file;         // +0x28
};

char *UiConfigTree::NextToken() {
    int done = 0;
    *tokenBuf = '\0';

    do {
        if (strlen(cursor)) {
            char *dst = tokenBuf;

            while (*cursor != '\0' && (isspace)(*cursor)) {
                cursor++;
            }

            if (*cursor == '"') {
                char prev = '\0';
                while (*cursor != '\0' && *cursor != '"') {
                    if (*cursor == '_') {
                        *dst = ' ';
                        prev = ' ';
                        dst++;
                        cursor++;
                    } else if (*cursor == ' ') {
                        if (prev != ' ') {
                            *dst = ' ';
                            prev = ' ';
                            dst++;
                        } else {
                            cursor++;
                        }
                    } else if (*cursor > ' ') {
                        *dst = *cursor;
                        cursor++;
                        prev = *dst;
                        dst++;
                    } else {
                        cursor++;
                    }
                }
            } else if (*cursor == '(' || *cursor == ')') {
                *dst = *cursor;
                dst++;
                cursor++;
            } else {
                while (*cursor != '\0' && !(isspace)(*cursor)) {
                    *dst++ = *cursor;
                    cursor++;
                }
            }

            *dst = '\0';
            if (tokenBuf != dst) {
                done = 1;
            }
        } else {
            if (!fgets(lineBuf, 510, file)) {
                done = 1;
            }
            cursor = lineBuf;
        }
    } while (!done);

    if (strlen(tokenBuf)) {
        return tokenBuf;
    }
    return 0;
}

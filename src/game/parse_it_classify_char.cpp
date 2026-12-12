#include <ctype.h>

/*
 * Retail span: [0x1f170, 0x1f2d1) (353 bytes)
 * Provisional symbol: provisional_sub_1f170
 * Semantic name: ParseIt_ClassifyChar
 *
 * Character classifier callback passed to ParseIt_Normalize (0x1f2e0).
 * Returns:
 *   1 for alphanumeric characters (via MSVCRT isalnum) or '_'
 *   2 for punctuation/operator delimiter tokens
 *   0 for all other characters (treated as whitespace/separators)
 */
extern "C" int __fastcall ParseIt_ClassifyChar(char ch) {
    if (MB_CUR_MAX > 1 ? _isctype((unsigned char)ch, _ALPHA | _DIGIT)
                       : (_pctype[(unsigned char)ch] & (_ALPHA | _DIGIT))) {
        return 1;
    }
    if (ch == ';') {
        return 2;
    }
    if (ch == '"') {
        return 2;
    }
    if (ch == '{') {
        return 2;
    }
    if (ch == '}') {
        return 2;
    }
    if (ch == '\'') {
        return 2;
    }
    if (ch == '=') {
        return 2;
    }
    if (ch == '!') {
        return 2;
    }
    if (ch == '<') {
        return 2;
    }
    if (ch == '>') {
        return 2;
    }
    if (ch == '.') {
        return 2;
    }
    if (ch == ',') {
        return 2;
    }
    if (ch == '(') {
        return 2;
    }
    if (ch == ')') {
        return 2;
    }
    if (ch == '[') {
        return 2;
    }
    if (ch == ']') {
        return 2;
    }
    if (ch == '*') {
        return 2;
    }
    if (ch == '^') {
        return 2;
    }
    if (ch == '+') {
        return 2;
    }
    if (ch == '/') {
        return 2;
    }
    if (ch == '-') {
        return 2;
    }
    if (ch == '#') {
        return 2;
    }
    if (ch == '_') {
        return 1;
    }
    return 0;
}

#include <ctype.h>

/*
 * Retail span: [0x1fe30, 0x1feed) (189 bytes) in GOG 2.1.0.46 DKREIGN.EXE
 * Provisional symbol: provisional_sub_1fe30
 * Semantic name: ParseIt_ClassifyScriptChar
 * Source unit: Parse_it.c (adjacent to ParseIt_Normalize 0x1f2e0,
 *   ParseIt_ReadToken 0x1fef0, ParseIt_DispatchStatement 0x20450).
 *
 * Character classifier called directly during script preprocessing (0x1fbfd)
 * and passed as the callback to ParseIt_Normalize (0x1f2e0) from
 * ParseIt_DispatchStatement (0x20478).
 *
 * Returns:
 *   1 for alphanumeric characters (isalnum), '.', or '_'
 *   0 for whitespace (isspace), non-graphic characters, or '\r'
 *   2 for other graphic characters (isgraph && ch != '\r')
 */
/*
 * Note: Retail Parse_it.c was compiled as C, where VC4.2 <ctype.h> expands
 * isalnum/isspace/isgraph to inline MB_CUR_MAX/_isctype/_pctype expressions
 * (gated by #ifndef __cplusplus). Passing signed char ch preserves retail's
 * movsx sign-extension into the _pctype/_isctype call.
 */
extern "C" int __fastcall ParseIt_ClassifyScriptChar(char ch) {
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

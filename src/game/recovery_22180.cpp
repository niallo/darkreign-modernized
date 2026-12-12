/*
 * Recovery of 0x22180 (157 B, [0x22180, 0x2221d))
 * Queue symbol: @ParseIt_GetTerminator@8
 */

#include <string.h>
#include "retail_strings.h"

extern "C" {
    extern const char g_parseItTermNewlineDefine[];
    extern const char g_parseItTermNewline16[];
    extern const char g_parseItTermBraceSemi[];
    extern const char g_parseItTermEndData[];
    extern const char g_parseItTermBrace[];
    extern const char g_parseItTermParen11[];
    extern const char g_parseItTermParen12[];
    extern const char g_parseItTermSemi[];
}

extern "C" char *__fastcall ParseIt_GetTerminator(int blockType, char *outTerminator) {
    switch (blockType) {
        case 5:
            strcpy(outTerminator, DR_STR(g_parseItTermBraceSemi, "};"));
            return outTerminator;
        case 7:
            strcpy(outTerminator, DR_STR(g_parseItTermNewlineDefine, "\n"));
            return outTerminator;
        case 8:
            strcpy(outTerminator, DR_STR(g_parseItTermEndData, "#END_DATA"));
            return outTerminator;
        case 11:
            strcpy(outTerminator, DR_STR(g_parseItTermParen11, ")"));
            return outTerminator;
        case 12:
            strcpy(outTerminator, DR_STR(g_parseItTermParen12, ")"));
            return outTerminator;
        case 13:
            strcpy(outTerminator, DR_STR(g_parseItTermBrace, "}"));
            return outTerminator;
        case 16:
            strcpy(outTerminator, DR_STR(g_parseItTermNewline16, "\n"));
            return outTerminator;
        default:
            strcpy(outTerminator, DR_STR(g_parseItTermSemi, ";"));
            return outTerminator;
    }
}

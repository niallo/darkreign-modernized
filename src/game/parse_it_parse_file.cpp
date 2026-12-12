// LP64 override for src/parse_it_parse_file.cpp (ParseIt_ParseFile, RVA 0x1f990).
// Uses the true LP64 ParseItContext layout (matching parse_it_create.cpp and
// parse_it_add_search_path.cpp) so ctx->searchPaths is at offset 32 (not 16)
// and uses LinkList directly, allowing #include "aipdef.h" to resolve in AIPs.

#include <stdio.h>
#include <string.h>
#include "game_report.h"
#include "game_error.h"
#include "linklist.h"
#include "retail_strings.h"

struct ParseItEntry;
struct ParseItRecord;

struct ParseItContext {
    int reserved0;
    ParseItEntry *entries;
    int reserved8;
    ParseItRecord *records;
    LinkList searchPaths;
};

extern "C" {
extern const char g_parseItFile186[], g_parseItFormat186[];
extern const char g_parseItFile191[], g_parseItFormat191[];
extern const char g_parseItFile196[], g_parseItFormat196[];
extern const char g_parseItFile201[], g_parseItFormat201[];

extern const char g_parseItPathConcatFmt[];
extern const char g_parseItReadModeSearch[];
extern const char g_parseItReadModeDirect[];
extern const char g_parseItErrSeekEnd[];
extern const char g_parseItErrAllocBuf[];
extern const char g_parseItErrSeekStart[];
extern const char g_parseItTermSemi[];
extern const char g_parseItTermBraceSemi[];
extern const char g_parseItTermNewlineDefine[];
extern const char g_parseItTermEndData[];
extern const char g_parseItTermParen11[];
extern const char g_parseItTermParen12[];
extern const char g_parseItTermBrace[];
extern const char g_parseItTermNewline16[];

void __fastcall provisional_sub_1ef70(const char *message, int selector);
int __fastcall ParseIt_ClassifyScriptChar(char ch);
int __fastcall ParseIt_ReadToken(const char *buffer, int *offset, int length, char *outToken);
int __fastcall ParseIt_ClassifyToken(ParseItContext *ctx, const char *token);
int __fastcall ParseIt_ReadStatement(const char *text, int *pos, int endPos,
                                     const unsigned char *terminator, char **outBuf);
int __fastcall ParseIt_DispatchStatement(const char *text, int *pos, int endPos,
                                         ParseItContext *ctx, int tokenType,
                                         const char *token, char **stmtBuf);
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slotPtr);
}

static inline void ParseIt_ReportInline(const char *message, int selector) {
    switch (selector) {
    case 0:
        g_reportFile = DR_STR(g_parseItFile186, "D:\\Dev\\Projects\\DarkReign\\Parse_it.c");
        g_reportLine = 186;
        Game_Report(2, DR_STR(g_parseItFormat186, "%s"), message);
        break;
    case 1:
        g_reportFile = DR_STR(g_parseItFile191, "D:\\Dev\\Projects\\DarkReign\\Parse_it.c");
        g_reportLine = 191;
        Game_Report(1, DR_STR(g_parseItFormat191, "%s"), message);
        break;
    case 2:
        g_errorFile = DR_STR(g_parseItFile196, "D:\\Dev\\Projects\\DarkReign\\Parse_it.c");
        g_errorLine = 196;
        Game_Error(4, DR_STR(g_parseItFormat196, "%s"), message);
        break;
    default:
        g_reportFile = DR_STR(g_parseItFile201, "D:\\Dev\\Projects\\DarkReign\\Parse_it.c");
        g_reportLine = 201;
        Game_Report(4, DR_STR(g_parseItFormat201, "%s"), message);
        break;
    }
}

extern "C" int __fastcall ParseIt_ParseFile(const char *filename, ParseItContext *ctx) {
    char fullPath[256];
    char token[80];
    char terminator[80];
    int pos = 0;
    FILE *fp = NULL;
    int i = 0;
    int opened = 0;

    while (i < ctx->searchPaths.count && !opened) {
        sprintf(fullPath, DR_STR(g_parseItPathConcatFmt, "%s%s"),
                (const char *)List_At(&ctx->searchPaths, i), filename);
        fp = fopen(fullPath, DR_STR(g_parseItReadModeSearch, "r"));
        opened = (fp != NULL);
        i++;
    }

    if (!opened) {
        fp = fopen(filename, DR_STR(g_parseItReadModeDirect, "r"));
        if (fp == NULL) {
            return 10;
        }
    }

    int inBlockComment = 0;
    int inLineComment = 0;
    int pendingSlash = 0;
    int pendingStar = 0;

    if (fseek(fp, 0, SEEK_END) != 0) {
        ParseIt_ReportInline(
            DR_STR(g_parseItErrSeekEnd, "Unable to seek to end of file while preprocessing script"),
            2);
    }

    char *fileBuf = (char *)Game_Allocate((unsigned)ftell(fp));
    if (fileBuf == NULL) {
        ParseIt_ReportInline(
            DR_STR(g_parseItErrAllocBuf, "Unable to allocate memory for buffer while preprocessing script"),
            2);
    }

    char *writePtr = fileBuf;
    if (fseek(fp, 0, SEEK_SET) != 0) {
        provisional_sub_1ef70(
            DR_STR(g_parseItErrSeekStart, "Unable to seek to start of file"),
            2);
    }

    while (!feof(fp)) {
        char ch = (char)getc(fp);
        int charClass = ParseIt_ClassifyScriptChar(ch);

        if (pendingSlash) {
            pendingSlash = 0;
            if (ch == '/') {
                inLineComment = 1;
            } else if (ch == '*') {
                inBlockComment = 1;
            } else {
                *writePtr++ = '/';
                inBlockComment = 0;
                inLineComment = 0;
            }
        }

        if (inLineComment) {
            if (ch == '\n' || ch == '\r') {
                inLineComment = 0;
                *writePtr++ = ch;
            }
        } else if (inBlockComment) {
            if (pendingStar) {
                if (ch == '/') {
                    inBlockComment = 0;
                } else {
                    pendingStar = 0;
                }
            }
            if (ch == '*') {
                pendingStar = 1;
            }
        } else {
            if (charClass == 2) {
                if (ch == '/') {
                    pendingSlash = 1;
                } else {
                    *writePtr++ = ch;
                }
            } else if (charClass == 3) {
                break;
            } else {
                *writePtr++ = ch;
            }
        }
    }

    int length = (int)(writePtr - fileBuf);
    int status = 0;
    char *scriptText = fileBuf;

    while (status == 0) {
        int tokenType = -1;
        if (ParseIt_ReadToken(scriptText, &pos, length, token) != -1) {
            tokenType = ParseIt_ClassifyToken(ctx, token);
        }
        if (tokenType == -1) {
            status = 0;
            break;
        }

        char *stmtBuf = (char *)Game_Allocate(1);
        switch (tokenType) {
        case 5:
            strcpy(terminator, DR_STR(g_parseItTermBraceSemi, "};"));
            break;
        case 7:
            strcpy(terminator, DR_STR(g_parseItTermNewlineDefine, "\n"));
            break;
        case 8:
            strcpy(terminator, DR_STR(g_parseItTermEndData, "#END_DATA"));
            break;
        case 11:
            strcpy(terminator, DR_STR(g_parseItTermParen11, ")"));
            break;
        case 12:
            strcpy(terminator, DR_STR(g_parseItTermParen12, ")"));
            break;
        case 13:
            strcpy(terminator, DR_STR(g_parseItTermBrace, "}"));
            break;
        case 16:
            strcpy(terminator, DR_STR(g_parseItTermNewline16, "\n"));
            break;
        default:
            strcpy(terminator, DR_STR(g_parseItTermSemi, ";"));
            break;
        }

        status = ParseIt_ReadStatement(scriptText, &pos, length,
                                       (const unsigned char *)terminator, &stmtBuf);
        if (status == 0) {
            status = ParseIt_DispatchStatement(scriptText, &pos, length, ctx,
                                               tokenType, token, &stmtBuf);
        }
        Game_FreeSlot(&stmtBuf);
        if (tokenType == -1) {
            break;
        }
    }

    fclose(fp);
    Game_FreeSlot(&fileBuf);
    return status;
}

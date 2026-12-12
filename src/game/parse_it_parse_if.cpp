#include <string.h>

extern "C" {
extern const char g_parseItOpenParen[];

void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);

double __fastcall ParseIt_EvalExpr(void *parser, int startIndex, int endIndex,
                                   int *tokenTypes, double *tokenValues,
                                   const char *tokens, int *tokenInts,
                                   int *outUnused, int *outCond, int *outErr);
int __fastcall ParseIt_ReadToken(const char *text, int *pos, int endPos, char *outToken);
int __fastcall ParseIt_ClassifyToken(void *parser, const char *token);
int __fastcall ParseIt_ReadStatement(const char *text, int *pos, int endPos,
                                     const char *terminator, char **outBuf);
int __fastcall ParseIt_DispatchStatement(const char *text, int *pos, int endPos,
                                         void *parser, int tokenKind,
                                         const char *token, char **stmtBuf);
int __fastcall ParseIt_ReadAndClassifyToken(const char *text, int *pos, int endPos,
                                            void *parser, char *outToken);
int __fastcall ParseIt_FindMatchingBrace(const char *text, int startPos, int endPos);
char *__fastcall ParseIt_GetTerminator(int tokenKind, char *outBuf);
}

/*
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x21a00..0x21cd9 (729 bytes),
 * provisional_sub_21a00, belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
 */
extern "C" int __fastcall ParseIt_ParseIf(const char *text, int *pos, int textLen,
                                          void *parser, int tokenCount,
                                          int *tokenTypes, double *tokenValues,
                                          const char *tokens, int *tokenInts) {
    int evalErr = 0;
    if (memcmp(tokens, g_parseItOpenParen, 2) == 0) {
        int condUnused;
        int condResult;
        ParseIt_EvalExpr(parser, 1, tokenCount - 1, tokenTypes, tokenValues, tokens,
                         tokenInts, &condUnused, &condResult, &evalErr);

        int scanPos = *pos;
        char tok1[200];
        char tok2[200];
        char tok3[200];

        char *tmp1 = (char *)Game_Allocate(1);
        int ifTokenKind = -1;
        if (ParseIt_ReadToken(text, &scanPos, textLen, tok1) != -1) {
            ifTokenKind = ParseIt_ClassifyToken(parser, tok1);
        }
        Game_FreeSlot(&tmp1);

        int ifEndPos = 0;
        if (ifTokenKind == 13) {
            ifEndPos = ParseIt_FindMatchingBrace(text, scanPos, textLen);
        }
        int ifStartPos = scanPos;
        scanPos = ifEndPos + 1;

        char *tmp2 = (char *)Game_Allocate(1);
        int elseTokenKind = -1;
        if (ParseIt_ReadToken(text, &scanPos, textLen, tok2) != -1) {
            elseTokenKind = ParseIt_ClassifyToken(parser, tok2);
        }
        Game_FreeSlot(&tmp2);

        int hasElse;
        int elseStartPos = 0;
        int elseEndPos = 0;
        if (elseTokenKind == 14) {
            char *tmp3 = (char *)Game_Allocate(1);
            int braceKind = ParseIt_ReadAndClassifyToken(text, &scanPos, textLen, parser, tok3);
            Game_FreeSlot(&tmp3);
            if (braceKind == 13) {
                elseEndPos = ParseIt_FindMatchingBrace(text, scanPos, textLen);
            }
            elseStartPos = scanPos;
            hasElse = 1;
        } else {
            hasElse = 0;
        }

        if (!hasElse) {
            elseEndPos = ifEndPos;
        }

        if (condResult) {
            int status = 0;
            int tokKind;
            do {
                if (status != 0) {
                    break;
                }
                char tok[80];
                tokKind = -1;
                if (ParseIt_ReadToken(text, &ifStartPos, ifEndPos, tok) != -1) {
                    tokKind = ParseIt_ClassifyToken(parser, tok);
                }
                if (tokKind == -1) {
                    break;
                }
                char *stmtBuf = (char *)Game_Allocate(1);
                char delimBuf[80];
                status = ParseIt_ReadStatement(text, &ifStartPos, ifEndPos,
                                               ParseIt_GetTerminator(tokKind, delimBuf),
                                               &stmtBuf);
                if (status == 0) {
                    status = ParseIt_DispatchStatement(text, &ifStartPos, ifEndPos,
                                                       parser, tokKind, tok, &stmtBuf);
                }
                Game_FreeSlot(&stmtBuf);
            } while (tokKind != -1);
        } else {
            int status = 0;
            int tokKind;
            do {
                if (status != 0) {
                    break;
                }
                char tok[80];
                tokKind = -1;
                if (ParseIt_ReadToken(text, &elseStartPos, elseEndPos, tok) != -1) {
                    tokKind = ParseIt_ClassifyToken(parser, tok);
                }
                if (tokKind == -1) {
                    break;
                }
                char *stmtBuf = (char *)Game_Allocate(1);
                char delimBuf[80];
                status = ParseIt_ReadStatement(text, &elseStartPos, elseEndPos,
                                               ParseIt_GetTerminator(tokKind, delimBuf),
                                               &stmtBuf);
                if (status == 0) {
                    status = ParseIt_DispatchStatement(text, &elseStartPos, elseEndPos,
                                                       parser, tokKind, tok, &stmtBuf);
                }
                Game_FreeSlot(&stmtBuf);
            } while (tokKind != -1);
        }

        *pos = elseEndPos + 1;
        return evalErr;
    } else {
        return -1;
    }
}

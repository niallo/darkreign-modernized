// GOG 2.1.0.46 DKREIGN.EXE RVA [0x9a320, 0x9a3ed) (205 bytes).
// Queue provisional symbol: provisional_sub_9a320.
// Parses a parenthesized/braced list of child criteria for CritOR / CritAND in Tfendcnd.c.
#include <string.h>
#include "tfparse.h"
#include "retail_strings.h"

struct GLL;

struct TfendcndCriteria {
    int type;
    GLL *subCriteriaList;
};

extern "C" {
int __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
int __fastcall Tfparse_ExpectCloseBrace(TextReader *reader);
int __fastcall Tfparse_PeekToken(TextReader *reader, char *buffer, int capacity);
GLL *__fastcall GLL_Create(void);
void __fastcall GLL_Insert(GLL *list, void *item);
int __fastcall provisional_Tfendcnd_c_routine_at_0x99190(TextReader *reader, TfendcndCriteria **outCriteria);
extern const char g_tfendcndCloseBrace[];
}

extern "C" int __fastcall Tfendcnd_ParseCriteriaList(TextReader *reader, TfendcndCriteria *criteria)
{
    TfendcndCriteria *childCriteria;
    char token[1000];
    int done;

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    if (!Tfparse_ExpectOpenBrace(reader)) {
        return 0;
    }

    criteria->subCriteriaList = GLL_Create();

    do {
        if (!provisional_Tfendcnd_c_routine_at_0x99190(reader, &childCriteria)) {
            return 0;
        }
        GLL_Insert(criteria->subCriteriaList, childCriteria);
        token[0] = '\0';
        Tfparse_PeekToken(reader, token, sizeof(token));
        done = (memcmp(token, DR_STR(g_tfendcndCloseBrace, "}"), 2) == 0);
    } while (!done);

    return Tfparse_ExpectCloseBrace(reader) != 0;
}

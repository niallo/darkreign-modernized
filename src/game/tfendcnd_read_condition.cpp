// GOG 2.1.0.46 DKREIGN.EXE RVA [0x9adf0,0x9af37).
// Former entry binding: @provisional_read_condition_9adf0@4.
// Field names describe serialized positions, not recovered original identifiers.
#include <string.h>
#include "tfparse.h"
#include "retail_strings.h"
struct TfendcndCriteria;
struct TfendcndCondition {
    int firstArgument;
    int thirdArgument;
    int secondArgument;
    int fourthArgument;
    TfendcndCriteria *criteria;
    char name[60];
};
extern "C" {
void *__fastcall Game_Allocate(unsigned size);
int __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
int __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
int __fastcall Tfparse_ExpectOpenBrace(TextReader *);
int __fastcall Tfparse_ExpectCloseBrace(TextReader *);
int __fastcall provisional_Tfendcnd_c_routine_at_0x99190(TextReader *, TfendcndCriteria **);
void __cdecl Tfparse_ReportError(TextReader *, const char *, ...);
extern const char *g_tfparseErrorFile;
extern int g_tfparseErrorLine;
extern const char retail_source_path_001f3464[];
extern const char retail_source_path_001f34a4[];
extern const char g_tfendcndConditionHeaderError[];
extern const char g_tfendcndConditionBodyError[];
}
// Pinned VC4.2 intrinsic strcpy behavior is intentional. Retail allocates 80
// bytes yet reads a string with capacity 64 before copying to the 60-byte tail.
// Do not add a bounds clamp or initialize locals on diagnostic fallthrough.
extern "C" TfendcndCondition *__fastcall Tfendcnd_ReadCondition(TextReader *reader)
{
    int firstArgument, secondArgument, thirdArgument, fourthArgument;
    char token[64];
    char name[64];
    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadIntegerToken(reader, token, &firstArgument) ||
        !Tfparse_ReadIntegerToken(reader, token, &secondArgument) ||
        !Tfparse_ReadIntegerToken(reader, token, &thirdArgument) ||
        !Tfparse_ReadIntegerToken(reader, token, &fourthArgument) ||
        !Tfparse_ReadStringToken(reader, name, 64) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_tfparseErrorFile = DR_STR(retail_source_path_001f3464, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 1470;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndConditionHeaderError, "Text file syntax error"));
    }
    TfendcndCondition *condition = (TfendcndCondition *)Game_Allocate(sizeof(TfendcndCondition));
    condition->firstArgument = firstArgument;
    condition->secondArgument = secondArgument;
    condition->thirdArgument = thirdArgument;
    condition->fourthArgument = fourthArgument;
    strcpy(condition->name, name);
    if (!Tfparse_ExpectOpenBrace(reader) ||
        !provisional_Tfendcnd_c_routine_at_0x99190(reader, &condition->criteria) ||
        !Tfparse_ExpectCloseBrace(reader)) {
        g_tfparseErrorFile = DR_STR(retail_source_path_001f34a4, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_tfparseErrorLine = 1492;
        Tfparse_ReportError(reader, DR_STR(g_tfendcndConditionBodyError, "Text file syntax error"));
    }
    return condition;
}

// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9abc0, 0x9acb6) (246 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (line 1335).
// Former queue symbol: provisional_sub_9abc0.
// Parses CritStealPlan(player, name) criteria.

#include <string.h>

#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndStealPlanCriteria {
    unsigned short type;
    unsigned short reserved;
    char *name;
    unsigned short state;
    unsigned char player;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned int size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
int __fastcall Tfparse_ReadStringToken(TextReader *reader, char *buffer, int maxLength);

// Externally bound retail .data strings in Tfendcnd.c (0x1f33f4..0x1f3404).
extern const char g_tfendcndStealPlanPlayerExpected[];
extern const char g_tfendcndStealPlanNameExpected[];
extern const char g_tfendcndStealPlanNameAssert[];
extern const char retail_source_path_001f3404[];

int __fastcall Tfendcnd_ParseStealPlan(TextReader *reader, TfendcndStealPlanCriteria *criteria)
{
    char *name;
    int player;
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &player)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndStealPlanPlayerExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadStringToken(reader, token, 64)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndStealPlanNameExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    name = (char *)Game_Allocate(strlen(token) + 1);
    if (!name) {
        DR_ASSERT_FILE_AT(
            1335,
            retail_source_path_001f3404,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndStealPlanNameAssert,
            "name");
    }

    strcpy(name, token);
    criteria->state = 0;
    criteria->player = (unsigned char)player;
    criteria->name = name;
    return 1;
}
}

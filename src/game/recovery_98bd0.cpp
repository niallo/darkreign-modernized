#include "game_error.h"
#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndGiveBonusCredits {
    int teamId;
    int credits;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_Assert(int line, const char *file, const char *expr);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);

extern const char g_tfendcndGiveCreditsErrorFile[];
extern const char g_tfendcndGiveCreditsErrorMsg[];
extern const char g_tfendcndGiveCreditsAssertExpr[];
extern const char g_tfendcndGiveCreditsAssertFile[];
}

// Retail RVA 0x98bd0 (173 bytes, [0x98bd0, 0x98c7d)), provisional_sub_98bd0
// Source unit: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 328, 342)
extern "C" TfendcndGiveBonusCredits *__fastcall Tfendcnd_ParseGiveCredits(
    TextReader *reader,
    int defaultTeam)
{
    int teamId;
    int credits;
    char token[64];
    TfendcndGiveBonusCredits *givebonuscreditsptr;

    if (!Tfparse_ExpectOpenParen(reader) ||
        !Tfparse_ReadIntegerToken(reader, token, &teamId) ||
        !Tfparse_ReadIntegerToken(reader, token, &credits) ||
        !Tfparse_ExpectCloseParen(reader)) {
        g_errorFile = DR_STR(g_tfendcndGiveCreditsErrorFile, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_errorLine = 328;
        Game_Error(2, DR_STR(g_tfendcndGiveCreditsErrorMsg, "Unable to parse GiveCredits"));
    }

    if (teamId < 0 || teamId > 9) {
        teamId = defaultTeam;
    }

    givebonuscreditsptr = (TfendcndGiveBonusCredits *)Game_Allocate(sizeof(TfendcndGiveBonusCredits));
    if (!givebonuscreditsptr) {
        DR_ASSERT_FILE_AT(
            342,
            g_tfendcndGiveCreditsAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndGiveCreditsAssertExpr,
            "givebonuscreditsptr");
    }

    givebonuscreditsptr->teamId = teamId;
    givebonuscreditsptr->credits = credits;
    return givebonuscreditsptr;
}

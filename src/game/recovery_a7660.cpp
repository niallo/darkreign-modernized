#include "retail_strings.h"

/*
 * Retail RVA 0xa7660 (109 bytes), queue symbol provisional_sub_a7660.
 * Parses a parenthesized triple of FSM slot name tokens for an AI team.
 */

struct TfparseContext;
struct AiTeamConfig;

extern "C" {
int __fastcall Tfparse_ExpectOpenParen(TfparseContext *parser);
int __fastcall Tfparse_ReadStringToken(TfparseContext *parser, char *buffer, int maxLen);
void __fastcall Tfparse_ReportExpected(TfparseContext *parser, const char *expected, const char *found);
int __fastcall Tfparse_ExpectCloseParen(TfparseContext *parser);
void __fastcall Ai_SetTeamFsmSlotName(AiTeamConfig *team, int slotIndex, const char *slotName);

extern char text_1f69f0[];
}

extern "C" int __fastcall Tfparse_ParseTeamFsmSlotNames(TfparseContext *parser, AiTeamConfig *team)
{
    char tokenBuffer[64];
    int slotIndex;

    if (!Tfparse_ExpectOpenParen(parser)) {
        return 0;
    }

    for (slotIndex = 0; slotIndex < 3; slotIndex++) {
        if (!Tfparse_ReadStringToken(parser, tokenBuffer, sizeof(tokenBuffer))) {
            Tfparse_ReportExpected(parser, DR_STR(text_1f69f0, ""), tokenBuffer);
            return 0;
        }
        Ai_SetTeamFsmSlotName(team, slotIndex, tokenBuffer);
    }

    return Tfparse_ExpectCloseParen(parser) != 0;
}

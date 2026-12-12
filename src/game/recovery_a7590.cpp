// Recovery of Tfscen_ParseTeamAlliances (RVA 0xa7590, 198 B, [0xa7590, 0xa7656)).
// Queue/legacy symbol: @provisional_sub_a7590@8
// Source file clue: D:\Dev\Projects\DarkReign\Tfscen.c (line 140).

#include "game_error.h"
#include "retail_strings.h"
#include "text_reader.h"
#include "tfparse.h"

extern "C" {

unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
int __fastcall NetSession_IsActive(void);
void __fastcall provisional_team_1bb0(int teamIndex, int otherTeam, int relationship);

extern int g_tacticsUsePrimarySession; // RVA 0x34f294

extern const char retail_source_path_001f6994[];     // RVA 0x1f6994
extern const char g_tfscenAlliancesExpected[];       // RVA 0x1f6990
extern const char g_tfscenInvalidAllianceStateFmt[]; // RVA 0x1f69b8

int __fastcall Tfscen_ParseTeamAlliances(TextReader *reader, int teamIndex) {
    int state;
    char token[64];
    int otherTeam;

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    for (otherTeam = 0; otherTeam < 8; ++otherTeam) {
        if (!Tfparse_ReadIntegerToken(reader, token, &state)) {
            Tfparse_ReportExpected(
                reader,
                DR_STR(g_tfscenAlliancesExpected, ""),
                token);
            return 0;
        }

        if (teamIndex != otherTeam) {
            if (!NetSession_IsActive()) {
                if (!g_tacticsUsePrimarySession) {
                    switch (state) {
                    case 0:
                        provisional_team_1bb0(teamIndex, otherTeam, 1);
                        break;
                    case 1:
                        provisional_team_1bb0(teamIndex, otherTeam, 2);
                        break;
                    case 2:
                        provisional_team_1bb0(teamIndex, otherTeam, 4);
                        break;
                    default:
                        g_errorFile = DR_STR(retail_source_path_001f6994, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
                        g_errorLine = 140;
                        Game_Error(
                            2,
                            DR_STR(g_tfscenInvalidAllianceStateFmt, "Invalid alliance state [%d] 0=enemy, 1=neutral, 2=ally"),
                            state);
                        break;
                    }
                }
            }
        }
    }

    return Tfparse_ExpectCloseParen(reader) != 0;
}

} // extern "C"

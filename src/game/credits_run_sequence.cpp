#include <stdio.h>
#include <string.h>

#include "game_report.h"
#include "team_data.h"

extern "C" {
extern int credits_helper_13;
extern void **creditTeams;
extern char g_gameDirectory[];

void __fastcall Progress_DrawRow(const char *text);
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first, const char *second, const char *name, const char *extension);
void *__fastcall provisional_sub_12610(const char *path);

void __fastcall AiTeam_SetProfile(void *teamAi, void *aip);
void __fastcall AiTeam_DisplayGridCell(void *teamAi, int x, int y);
void __fastcall AiTeam_DisplayMap(void *teamAi, const char *arg);
void __fastcall Ai_DisplayAipParameters(void *teamAi);
void __fastcall provisional_sub_7a4e0(void *teamAi, const char *key, int value);
void __fastcall Ai_EnableTeam(int team);
void __fastcall Ai_DisableTeam(int team);
void __fastcall Console_SetPrompt(const char *prompt);
void __fastcall provisional_sub_95380(void);
void __fastcall Console_NextToken(void);
char *__fastcall Console_GetToken(void);
int __fastcall Console_GetTokenInteger(void);

void __fastcall Credits_RunSequence(void) {
    char path[260];
    char buf[200];
    char subcmd[32];
    void *teamAi;
    int done = 0;
    char printBlank = 1;

    Console_SetPrompt("AI> ");
    Progress_DrawRow("");
    Progress_DrawRow("AI Debug Console");
    Progress_DrawRow("Type exit to exit");

    do {
        if (printBlank) {
            Progress_DrawRow("");
        }
        printBlank = 1;

        provisional_sub_95380();
        Console_NextToken();
        char *cmd = Console_GetToken();

        if (strcmp(cmd, "team") == 0) {
            Console_NextToken();
            int team = Console_GetTokenInteger();
            if (team < 9 && team >= 0) {
                credits_helper_13 = team;
                sprintf(buf, "Changed to Team #%d", team);
                Progress_DrawRow(buf);
            } else {
                Progress_DrawRow("team team#");
            }
        } else if (strcmp(cmd, "enable_all") == 0) {
            for (credits_helper_13 = 0; credits_helper_13 < 9; credits_helper_13++) {
                if (g_teamData[credits_helper_13].type == 2) {
                    Ai_EnableTeam(credits_helper_13);
                    sprintf(buf, "AI processing enabled for team %d", credits_helper_13);
                    Progress_DrawRow(buf);
                }
            }
        } else if (strcmp(cmd, "disable_all") == 0) {
            for (credits_helper_13 = 0; credits_helper_13 < 9; credits_helper_13++) {
                if (g_teamData[credits_helper_13].type == 2) {
                    Ai_DisableTeam(credits_helper_13);
                    sprintf(buf, "AI processing disabled for team %d", credits_helper_13);
                    Progress_DrawRow(buf);
                }
            }
        } else if (strcmp(cmd, "enable") == 0) {
            if (credits_helper_13 >= 0 && credits_helper_13 < 9) {
                if (g_teamData[credits_helper_13].type == 2) {
                    Ai_EnableTeam(credits_helper_13);
                    sprintf(buf, "AI processing enabled for team %d", credits_helper_13);
                    Progress_DrawRow(buf);
                } else {
                    Progress_DrawRow("The team is not an ai team!");
                }
            } else {
                Progress_DrawRow("please specify a team with the team command");
            }
        } else if (strcmp(cmd, "disable") == 0) {
            if (credits_helper_13 >= 0 && credits_helper_13 < 9) {
                if (g_teamData[credits_helper_13].type == 2) {
                    Ai_DisableTeam(credits_helper_13);
                    sprintf(buf, "AI processing disabled for team %d", credits_helper_13);
                    Progress_DrawRow(buf);
                } else {
                    Progress_DrawRow("The team is not an ai team!");
                }
            } else {
                Progress_DrawRow("please specify a team with the team command");
            }
        } else if (strcmp(cmd, "load_aip") == 0) {
            Console_NextToken();
            char *filename = Console_GetToken();
            if (filename != 0) {
                if (credits_helper_13 >= 0 && credits_helper_13 < 9) {
                    teamAi = creditTeams[credits_helper_13];
                    Path_JoinParts(path, g_gameDirectory, 0, 0, filename, 0);
                    void *aip = provisional_sub_12610(path);
                    if (aip == 0) {
                        Progress_DrawRow("Could not find .AIP  file");
                        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Ai_debug.c";
                        g_reportLine = 187;
                        Game_Report(256, "AI Debug Console could not load aip file %s", path);
                    } else {
                        AiTeam_SetProfile(teamAi, aip);
                    }
                } else {
                    Progress_DrawRow("Select team number with team cmd");
                }
            } else {
                Progress_DrawRow("load_aip filename");
            }
        } else if (strcmp(cmd, "grid_cell") == 0 || strcmp(cmd, "gc") == 0) {
            Console_NextToken();
            int x = Console_GetTokenInteger();
            Console_NextToken();
            int y = Console_GetTokenInteger();
            if (credits_helper_13 >= 0 && credits_helper_13 < 9) {
                AiTeam_DisplayGridCell(creditTeams[credits_helper_13], x, y);
            } else {
                Progress_DrawRow("Select team number with team cmd");
            }
        } else if (strcmp(cmd, "map") == 0 || strcmp(cmd, "m") == 0) {
            Console_NextToken();
            char *mapArg = Console_GetToken();
            if (credits_helper_13 >= 0 && credits_helper_13 < 9) {
                AiTeam_DisplayMap(creditTeams[credits_helper_13], mapArg);
            } else {
                Progress_DrawRow("Select team number with team cmd");
            }
        } else if (strcmp(cmd, "aip") == 0 || strcmp(cmd, "m") == 0) {
            if (credits_helper_13 >= 0 && credits_helper_13 < 9) {
                teamAi = creditTeams[credits_helper_13];
                Console_NextToken();
                strcpy(subcmd, Console_GetToken());
                if (strcmp(subcmd, "display") == 0 || strcmp(subcmd, "dis") == 0) {
                    Ai_DisplayAipParameters(teamAi);
                } else {
                    Console_NextToken();
                    int val = Console_GetTokenInteger();
                    provisional_sub_7a4e0(teamAi, subcmd, val);
                }
            } else {
                Progress_DrawRow("Select team number with team cmd");
            }
        } else if (strcmp(cmd, "exit") == 0 || strcmp(cmd, "bye") == 0) {
            done = 1;
        } else if (strcmp(cmd, "?") == 0 || strcmp(cmd, "help") == 0) {
            Progress_DrawRow("AI Console");
            Progress_DrawRow("Help currently unavailable");
            Progress_DrawRow("exit or bye to quit");
        } else if (strcmp(cmd, "") == 0) {
            printBlank = 0;
        } else {
            Progress_DrawRow("Command not recognised");
        }
    } while (!done);
}
}

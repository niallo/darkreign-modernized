#include "dr_types.h"
// GOG 2.1.0.46 decoded RVA [0xaa240,0xaa461). Descriptive name, original spelling unknown.
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "retail_strings.h"
#include "team_data_full.h"
DR_I386_SIZE_CHECK(TfscenTeamStrideCheck, sizeof(TeamData) == 0x274);
DR_I386_SIZE_CHECK(TfscenTeamGroupCheck, offsetof(TeamData, group) == 0x18);
extern "C" {
extern char *endcond_paths[9];
const char *__fastcall Ai_GetTeamFsmSlotName(int team, int slot);
int __fastcall Team_GetRelationship(int first, int second);
extern const char g_tfscenTeamComment[];
extern const char g_tfscenTeamKeyword[];
extern const char g_tfscenTeamOpen[];
extern const char g_tfscenSideKeyword[];
extern const char g_tfscenSideFormat[];
extern const char g_tfscenGroupKeyword[];
extern const char g_tfscenGroupFormat[];
extern const char g_tfscenCreditKeyword[];
extern const char g_tfscenCreditFormat[];
extern const char g_tfscenCpuKeyword[];
extern const char g_tfscenCpuFormat[];
extern const char g_tfscenStartKeyword[];
extern const char g_tfscenStartFormat[];
extern const char g_tfscenEndKeyword[];
extern const char g_tfscenEndFormat[];
extern const char g_tfscenFsmKeyword[];
extern const char g_tfscenFsmOpen[];
extern const char g_tfscenFsmSeparator[];
extern const char g_tfscenFsmFormat[];
extern const char g_tfscenFsmClose[];
extern const char g_tfscenAllianceKeyword[];
extern const char g_tfscenAllianceOpen[];
extern const char g_tfscenAllianceSeparator[];
extern const char g_tfscenAllianceFormat[];
extern const char g_tfscenAllianceClose[];
extern const char g_tfscenTeamClose[];
}
extern "C" int __fastcall Tfscen_WriteTeamInformation(FILE *stream) {
    for (int team = 0; team < 9; ++team) {
        fprintf(stream, DR_STR(g_tfscenTeamComment, ";\n;Team information for team %d\n;\n"), team);
        fprintf(stream, DR_STR(g_tfscenTeamOpen, "%s(%d)\n{\n"), DR_STR(g_tfscenTeamKeyword, "SetTeam"), team);
        fprintf(stream, DR_STR(g_tfscenSideFormat, "  %s(%d)    ; (0=FreedomGuard, 1=Imperium, 2=Togran)\n"), DR_STR(g_tfscenSideKeyword, "SetTeamSide"), g_teamData[team].side);
        fprintf(stream, DR_STR(g_tfscenGroupFormat, "  %s(%d)\n"), DR_STR(g_tfscenGroupKeyword, "SetGroup"), g_teamData[team].group);
        fprintf(stream, DR_STR(g_tfscenCreditFormat, "  %s(%d)\n"), DR_STR(g_tfscenCreditKeyword, "SetCredit"), g_teamData[team].funds);
        fprintf(stream, DR_STR(g_tfscenCpuFormat, "  %s(%d)\n"), DR_STR(g_tfscenCpuKeyword, "SetCPULoad"), g_teamData[team].valueD4);
        if (g_teamData[team].value24C != -1)
            fprintf(stream, DR_STR(g_tfscenStartFormat, "  %s(%d %d)\n"), DR_STR(g_tfscenStartKeyword, "SetStartLocation"), g_teamData[team].value24C, g_teamData[team].value250);
        if (endcond_paths[team] && strlen(endcond_paths[team]))
            fprintf(stream, DR_STR(g_tfscenEndFormat, "  %s(%s)\n"), DR_STR(g_tfscenEndKeyword, "SetEnd"), endcond_paths[team]);
        int completeFsm = 1;
        for (int slot = 0; slot < 3; ++slot)
            if (!Ai_GetTeamFsmSlotName(team, slot)) completeFsm = 0;
        if (completeFsm) {
            fprintf(stream, DR_STR(g_tfscenFsmOpen, "  %s("), DR_STR(g_tfscenFsmKeyword, "SetFSM"));
            for (int slot = 0; slot < 3; ++slot) {
                if (slot) fprintf(stream, DR_STR(g_tfscenFsmSeparator, " "));
                fprintf(stream, DR_STR(g_tfscenFsmFormat, "%s"), Ai_GetTeamFsmSlotName(team, slot));
            }
            fprintf(stream, DR_STR(g_tfscenFsmClose, ")\n"));
        }
        fprintf(stream, DR_STR(g_tfscenAllianceOpen, "  %s("), DR_STR(g_tfscenAllianceKeyword, "SetAlliance"));
        for (int other = 0; other < 8; ++other) {
            if (other) fprintf(stream, DR_STR(g_tfscenAllianceSeparator, " "));
            int alliance;
            if (other == team) alliance = 2;
            else {
                switch (Team_GetRelationship(team, other)) {
                case 1: alliance = 0; break;
                case 2: alliance = 1; break;
                case 4: alliance = 2; break;
                default: alliance = 0; break;
                }
            }
            fprintf(stream, DR_STR(g_tfscenAllianceFormat, "%d"), alliance);
        }
        fprintf(stream, DR_STR(g_tfscenAllianceClose, ")\n"));
        fprintf(stream, DR_STR(g_tfscenTeamClose, "}\n\n"));
    }
    return 1; // Retail deliberately ignores fprintf errors.
}

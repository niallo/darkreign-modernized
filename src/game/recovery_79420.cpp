// Clean-room preservation recovery for GOG 2.1.0.46 DKREIGN.EXE.
// Span: [0x79420, 0x794bb) (155 bytes), queue symbol: provisional_sub_79420.
// Semantic name: AiTeam_UpdateResources (@AiTeam_UpdateResources@8).
// Source unit: D:\Dev\Projects\DarkReign\Ai_team.c.

#include "ai_resource.h"
#include "retail_strings.h"

extern "C" {

extern const char *g_reportFile; // RVA 0x327608
extern int g_reportLine;         // RVA 0x32772c

extern const char data_1e9150[]; // RVA 0x1e9150
extern const char data_1e9174[]; // RVA 0x1e9174
extern const char data_1e919c[]; // RVA 0x1e919c
extern const char data_1e91c0[]; // RVA 0x1e91c0

extern void __cdecl Game_Report(int level, const char *fmt, ...); // RVA 0x61c90
extern AiResourceSite *__fastcall provisional_Aibuild_c_routine_at_0x4b3a0(int resourceType, int index); // RVA 0x4b3a0
extern void __fastcall AiTeam_UpdateResourceRating(AiResourceContext *context, AiResourceTeam *team, AiResourceSite *site); // RVA 0x79240

struct AiTeamResourceState {
    unsigned char pad_00[0xb0];
    int resourcesUpdated;
};

void __fastcall AiTeam_UpdateResources(AiResourceContext *context, AiResourceTeam *team)
{
    g_reportFile = DR_STR(data_1e9150, "D:\\Dev\\Projects\\DarkReign\\Ai_team.c");
    g_reportLine = 1608;
    Game_Report(0x100, DR_STR(data_1e9174, "AI_Team::Update_Resources    Begins\n"));

    for (int resourceType = 0; resourceType < 2; ++resourceType) {
        int index = 0;
        AiResourceSite *site = provisional_Aibuild_c_routine_at_0x4b3a0(resourceType, 0);
        while (site != 0) {
            AiTeam_UpdateResourceRating(context, team, site);
            site = provisional_Aibuild_c_routine_at_0x4b3a0(resourceType, ++index);
        }
    }

    ((AiTeamResourceState *)team)->resourcesUpdated = 1;

    g_reportFile = DR_STR(data_1e919c, "D:\\Dev\\Projects\\DarkReign\\Ai_team.c");
    g_reportLine = 1639;
    Game_Report(0x100, DR_STR(data_1e91c0, "AI_Team::Update_Resources    Ends\n"));
}

}

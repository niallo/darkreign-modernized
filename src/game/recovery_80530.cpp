// LP64 override for src/recovery_80530.cpp (Endcond_LoadAIPForState).
// On LP64, EndcondState begins with 9 GenList* pointers (72 bytes) before aipFileName[16].

#include "retail_strings.h"

extern "C" {

extern const char *g_reportFile;
extern int g_reportLine;
extern int g_endcondLoadAipTeam;

extern const char retail_source_path_001eac1c[];
extern const char g_endcondMsgLoadAipStart[];
extern const char retail_source_path_001eac6c[];
extern const char g_endcondMsgLoadAipNotFound[];

extern void __cdecl Game_Report(int level, const char *fmt, ...);
extern void *__fastcall Ai_LoadAip(int team, const char *aipFileName);

struct EndcondStateAipInfo {
    unsigned char pad_00[72];
    char aipFileName[0x10];
    void *aipHandle;
};

int __fastcall Endcond_LoadAIPForState(EndcondStateAipInfo *stateInfo, int state)
{
    g_reportFile = DR_STR(retail_source_path_001eac1c, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
    g_reportLine = 2467;
    Game_Report(0x100, DR_STR(g_endcondMsgLoadAipStart, "Endcond_LoadAIPForState::Team %d State %d"), g_endcondLoadAipTeam, state);

    if (stateInfo->aipFileName[0] != '\0') {
        stateInfo->aipHandle = Ai_LoadAip(g_endcondLoadAipTeam, stateInfo->aipFileName);
        if (stateInfo->aipHandle == 0) {
            g_reportFile = DR_STR(retail_source_path_001eac6c, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
            g_reportLine = 2475;
            Game_Report(1, DR_STR(g_endcondMsgLoadAipNotFound, "AIP file %s not found for team %d state %d"), stateInfo->aipFileName, g_endcondLoadAipTeam, state);
        }
    } else {
        stateInfo->aipHandle = 0;
    }

    return 0;
}

}

// RVA 0x8b830 (22 B, [0x8b830, 0x8b846))
// Queue symbol: @Ai_GetTeamFsmName@4

struct AiTeamFsmEntry {
    const char *names[3];
    int activeIndex;
};

extern "C" AiTeamFsmEntry g_aiTeamFsms[];

extern "C" const char * __fastcall Ai_GetTeamFsmName(int teamId) {
    return g_aiTeamFsms[teamId].names[g_aiTeamFsms[teamId].activeIndex];
}

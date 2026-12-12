// Retail RVA: 0x107c0 (size 46 B)
// Queue symbol: provisional_sub_107c0

struct TeamRecord {
    int controlType;
    unsigned char padding[0x270];
};

extern "C" TeamRecord g_teamData[9];
extern "C" void __fastcall AI_Init(void);
extern "C" void __fastcall Ai_EnableTeam(int teamIndex);

extern "C" void __fastcall Team_InitAllAi(void) {
    AI_Init();
    for (int teamIndex = 0; teamIndex < 9; ++teamIndex) {
        if (g_teamData[teamIndex].controlType == 2) {
            Ai_EnableTeam(teamIndex);
        }
    }
}

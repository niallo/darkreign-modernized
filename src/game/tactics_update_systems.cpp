#include "win32_shims/windows.h"
#include "retail_strings.h"

// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x10f20, 0x1103a) (282 bytes).
// Queue symbol: provisional_sub_10f20 (Tactics frame systems update).

extern "C" {
extern unsigned int g_gameTick;                  // RVA 0x3275bc
extern const char g_tacticsProfileAiLabel[];     // RVA 0x1c698c ("\xda AI")
extern const char g_tacticsProfileBuildLabel[];  // RVA 0x1c6994 ("\xb3 Build")
extern const char g_tacticsProfilePathingLabel[];// RVA 0x1c699c ("\xb3 Pathing")
extern const char g_tacticsProfileRestLabel[];   // RVA 0x1c69a8 ("\xc0 The Rest")

void __cdecl Monochrome_ReportProfile(int row, const char *label, unsigned int sample); // RVA 0x32e70

void __fastcall Tactics_ProcessDefeatedTeams();  // RVA 0x111d0 (provisional)
void __fastcall Ai_Update();                     // RVA 0x88d20 (provisional)
void __fastcall Swave_Update();                  // RVA 0x54ae0
void __fastcall Vortex_Update();                 // RVA 0x8cb70
void __fastcall Team_UpdateTimers();             // RVA 0x70a10 (provisional)
void __fastcall Team_UpdateAlertTimers();        // RVA 0x70a80 (provisional)
void __fastcall Build_UpdateAll();               // RVA 0xc7d80 (provisional)
void __fastcall Path_UpdateSearch();             // RVA 0x7220 (provisional)
void __fastcall Unit_UpdateAll();                // RVA 0x17980 (provisional)
void __fastcall Projectile_UpdateAll();          // RVA 0x52550 (provisional)
void __fastcall Explosions_UpdateAll();          // RVA 0x53970
void __fastcall Ovl_UpdateVisibility();          // RVA 0x75860
void __fastcall Tactics_CheckVictory();          // RVA 0x10830
void __fastcall Sound_UpdateCd();                // RVA 0x34060
}

extern "C" void __fastcall Tactics_UpdateSystems() {
    LARGE_INTEGER restStart;
    LARGE_INTEGER restEnd;
    unsigned int restElapsed;

    QueryPerformanceCounter(&restStart);
    Tactics_ProcessDefeatedTeams();
    QueryPerformanceCounter(&restEnd);
    restElapsed = restEnd.LowPart - restStart.LowPart;

    {
        LARGE_INTEGER sectionStart;
        LARGE_INTEGER sectionEnd;
        QueryPerformanceCounter(&sectionStart);
        Ai_Update();
        QueryPerformanceCounter(&sectionEnd);
        Monochrome_ReportProfile(3, DR_STR(g_tacticsProfileAiLabel, "\xda AI"),
                                 sectionEnd.LowPart - sectionStart.LowPart);
    }

    QueryPerformanceCounter(&restStart);
    Swave_Update();
    Vortex_Update();
    Team_UpdateTimers();
    Team_UpdateAlertTimers();
    QueryPerformanceCounter(&restEnd);
    restElapsed += restEnd.LowPart - restStart.LowPart;

    {
        LARGE_INTEGER sectionStart;
        LARGE_INTEGER sectionEnd;
        QueryPerformanceCounter(&sectionStart);
        Build_UpdateAll();
        QueryPerformanceCounter(&sectionEnd);
        Monochrome_ReportProfile(4, DR_STR(g_tacticsProfileBuildLabel, "\xb3 Build"),
                                 sectionEnd.LowPart - sectionStart.LowPart);
    }

    {
        LARGE_INTEGER sectionStart;
        LARGE_INTEGER sectionEnd;
        QueryPerformanceCounter(&sectionStart);
        Path_UpdateSearch();
        QueryPerformanceCounter(&sectionEnd);
        Monochrome_ReportProfile(5, DR_STR(g_tacticsProfilePathingLabel, "\xb3 Pathing"),
                                 sectionEnd.LowPart - sectionStart.LowPart);
    }

    Unit_UpdateAll();

    QueryPerformanceCounter(&restStart);
    Projectile_UpdateAll();
    Explosions_UpdateAll();
    Ovl_UpdateVisibility();
    Tactics_CheckVictory();
    Sound_UpdateCd();
    QueryPerformanceCounter(&restEnd);
    Monochrome_ReportProfile(6, DR_STR(g_tacticsProfileRestLabel, "\xc0 The Rest"),
                             restElapsed + (restEnd.LowPart - restStart.LowPart));

    g_gameTick++;
}

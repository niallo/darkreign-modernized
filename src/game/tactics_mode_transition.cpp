// GOG 2.1.0.46 DKREIGN.EXE RVA [0xfaa0,0xfae3).
// Names and source types are provisional; only the observed ABI is intended.
extern "C" {
unsigned __fastcall Mouse_SetCursorVisible(unsigned visible);
unsigned char __fastcall Sound_HasRedbook();
unsigned __fastcall Sound_GetCdTrackCount();
unsigned __fastcall Random_NextClockSeeded(unsigned limit);
unsigned __fastcall Sound_PlayCdTrack(unsigned track);
unsigned __fastcall Pcx_ShowFullscreen(const char *root, const char *name);
extern unsigned g_runMode;
extern const char g_runLoadingPcx[];
extern const char g_runLoadingRoot[];

void __fastcall provisional_Tactics_mode_transition_helper() {
    Mouse_SetCursorVisible(0);
    if (g_runMode == 2 || g_runMode == 7) {
        if (Sound_HasRedbook()) {
            Sound_PlayCdTrack(Random_NextClockSeeded(Sound_GetCdTrackCount()) + 2);
        }
        Pcx_ShowFullscreen(g_runLoadingRoot, g_runLoadingPcx);
    }
}
}

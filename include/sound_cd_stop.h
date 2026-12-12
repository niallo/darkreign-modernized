#pragma once
#include "game_report.h"

extern "C" {
void __fastcall Sound_StopCd();
unsigned int __fastcall Sound_PlayCdTrack(unsigned int track);
extern void *g_soundRedbook;
extern unsigned int g_soundCdTrack;
extern int g_soundCdStopEnabled;
extern unsigned char g_soundCdPending;
extern const char g_soundCdStopSource[];
extern const char g_soundCdStopText[];
__declspec(dllimport) void __stdcall AIL_redbook_stop(void *redbook);
}

static inline void stopCdPlayback() {
    g_soundCdTrack = 0;
    if (g_soundRedbook && g_soundCdStopEnabled) {
        AIL_redbook_stop(g_soundRedbook);
        g_soundCdPending = 0;
        g_reportFile = g_soundCdStopSource;
        g_reportLine = 1585;
        Game_Report(16, g_soundCdStopText);
    }
}

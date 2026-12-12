#include "sound_cd_stop.h"

extern "C" {
extern unsigned int g_soundCdDeadline;
extern const char retail_source_path_001d1e74[], retail_source_path_001d1eb8[];
extern const char retail_source_path_001d1efc[];
extern const char g_cdUnfinishedText[], g_cdNextTrackText[], g_cdUnknownStatusText[];

__declspec(dllimport) unsigned int __stdcall AIL_ms_count();
__declspec(dllimport) unsigned int __stdcall AIL_redbook_status(void *);
__declspec(dllimport) unsigned int __stdcall AIL_redbook_track(void *);
__declspec(dllimport) unsigned int __stdcall AIL_redbook_position(void *);
__declspec(dllimport) void __stdcall AIL_redbook_track_info(void *, unsigned int,
                                                           unsigned int *, unsigned int *);
unsigned int __fastcall Sound_PlayCdTrack(unsigned int);

void __fastcall Sound_UpdateCd() {
    if (!g_soundRedbook || !g_soundCdPending || AIL_ms_count() < g_soundCdDeadline)
        return;

    unsigned int status = AIL_redbook_status(g_soundRedbook);
    switch (status) {
    case 1: {
        unsigned int track = AIL_redbook_track(g_soundRedbook);
        unsigned int position = AIL_redbook_position(g_soundRedbook);
        if (track && position && g_soundCdTrack == track) {
            unsigned int end;
            AIL_redbook_track_info(g_soundRedbook, track, 0, &end);
            g_soundCdDeadline = AIL_ms_count() - position + end + 100;
        }
        g_reportFile = retail_source_path_001d1e74;
        g_reportLine = 1640;
        Game_Report(16, g_cdUnfinishedText, g_soundCdDeadline);
        break;
    }
    case 3:
        g_reportFile = retail_source_path_001d1eb8;
        g_reportLine = 1646;
        Game_Report(16, g_cdNextTrackText, g_soundCdTrack + 1);
        Sound_PlayCdTrack(g_soundCdTrack + 1);
        break;
    default:
        g_reportFile = retail_source_path_001d1efc;
        g_reportLine = 1652;
        Game_Report(16, g_cdUnknownStatusText, status);
        g_soundCdTrack = 0;
        g_soundCdPending = 0;
    }
}
}

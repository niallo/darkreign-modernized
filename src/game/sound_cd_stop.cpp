#include "sound_cd_stop.h"

extern "C" {
unsigned int g_soundCdTrack;
int g_soundCdStopEnabled;
unsigned char g_soundCdPending;

extern const char g_soundCdStopSource[] = "D:\\Dev\\Projects\\DarkReign\\Sound.c";
extern const char g_soundCdStopText[] = "Stopping CD";

void __fastcall Sound_StopCd() {
    stopCdPlayback();
}
}




// The no-tracks path inlines the same stop operation as the adjacent Sound_StopCd.

extern "C" {
extern unsigned int g_soundFirstCdTrack;
extern unsigned int g_soundCdDeadline;
extern const char retail_source_path_001d1dc4[];
extern const char retail_source_path_001d1e00[];
extern const char g_soundCdPlayText[];
extern const char g_soundCdInvalidText[];

__declspec(dllimport) unsigned int __stdcall AIL_redbook_tracks(void *);
__declspec(dllimport) void __stdcall AIL_redbook_track_info(void *, unsigned int,
                                                          unsigned int *, unsigned int *);
__declspec(dllimport) unsigned int __stdcall AIL_redbook_play(void *, unsigned int, unsigned int);
__declspec(dllimport) unsigned int __stdcall AIL_ms_count();

unsigned int __fastcall Sound_PlayCdTrack(unsigned int track) {
    if (g_soundRedbook && g_soundCdStopEnabled) {
        unsigned int count = AIL_redbook_tracks(g_soundRedbook);
        if (!count) {
            stopCdPlayback();
            return g_soundCdTrack;
        } else {
            if (track > count || g_soundFirstCdTrack > track)
                track = g_soundFirstCdTrack;
            if (track >= 1 && track <= count) {
                unsigned int start, end;
                AIL_redbook_track_info(g_soundRedbook, track, &start, &end);
                AIL_redbook_play(g_soundRedbook, start, end);
                g_soundCdTrack = track;
                g_soundCdDeadline = AIL_ms_count() - start + end + 100;
                g_soundCdPending = 1;
                g_reportFile = retail_source_path_001d1dc4;
                g_reportLine = 1552;
                Game_Report(16, g_soundCdPlayText, count, track);
            } else {
                g_soundCdPending = 0;
                g_reportFile = retail_source_path_001d1e00;
                g_reportLine = 1559;
                Game_Report(16, g_soundCdInvalidText, count, track);
            }
        }
    } else {
        g_soundCdTrack = 0;
        return 0;
    }
    return g_soundCdTrack;
}
}

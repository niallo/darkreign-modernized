// Retail RVA: 0x187000 (202 bytes, [0x187000, 0x1870ca))
// Queue symbol: provisional_sub_187000
// Profile: vc42-squad

#include "retail_strings.h"

extern "C" {

__declspec(dllimport) int __cdecl sprintf(char* buffer, const char* format, ...);

extern char g_gameDirectory[];                   // RVA 0x34d9d6
extern int g_hasOriginalCd;                      // RVA 0x34d6fc
extern int g_hasExpansionCd;                     // RVA 0x34d6f8

extern const char g_shellStrMoviesFmt[];         // RVA 0x20edac ("%s\\movies\\%s.smk")
extern const char g_shellStrDkreignMovie[];      // RVA 0x20edc0 ("Dkreign")
extern const char g_shellStrCdMoviesFmt[];       // RVA 0x20edc8 ("%c:\\install\\data\\dark\\movies\\%s.smk")
extern const char g_shellStrShadowhand[];        // RVA 0x20edec ("Shadowhand")
extern const char g_shellStrCdData2Fmt[];        // RVA 0x20edf8 ("%c:\\install\\data2\\%s.smk")

void __fastcall Optical_InitDriveFlags(void);
unsigned char __fastcall Optical_GetSelectedDrive(void);
int __fastcall Optical_ProbeVolumeLabel(const char* volumeLabel);
int __fastcall RedSmk_PlayCenteredMovie(const char* path);

void __fastcall Shell_PlayMovie(const char* movieName) {
    char path[260];

    sprintf(path, DR_STR(g_shellStrMoviesFmt, "%s\\movies\\%s.smk"), g_gameDirectory, movieName);
    if (!RedSmk_PlayCenteredMovie(path)) {
        Optical_InitDriveFlags();
        if (g_hasOriginalCd) {
            if (Optical_ProbeVolumeLabel(DR_STR(g_shellStrDkreignMovie, "Dkreign"))) {
                sprintf(path,
                        DR_STR(g_shellStrCdMoviesFmt, "%c:\\install\\data\\dark\\movies\\%s.smk"),
                        Optical_GetSelectedDrive(),
                        movieName);
                RedSmk_PlayCenteredMovie(path);
            }
        } else if (g_hasExpansionCd) {
            if (Optical_ProbeVolumeLabel(DR_STR(g_shellStrShadowhand, "Shadowhand"))) {
                sprintf(path,
                        DR_STR(g_shellStrCdData2Fmt, "%c:\\install\\data2\\%s.smk"),
                        Optical_GetSelectedDrive(),
                        movieName);
                RedSmk_PlayCenteredMovie(path);
            }
        }
    }
}

}

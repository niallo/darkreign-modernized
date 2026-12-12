// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x186000, 0x18641c) (1052 bytes).
// Queue symbol: provisional_sub_186000.
// Source unit: Shell/shell.c (adjacent to 0x1856c0; called by shell screen
// transition dispatcher at 0x187dae..0x187fcf).

#include "header_settings.h"
#include "retail_strings.h"

extern "C" {

// Bound globals
extern ShellHeaderSettings headerSettings;  // RVA 0x20c220 (_headerSettings)
extern char g_gameDirectory[];              // RVA 0x34d9d6 (_g_gameDirectory)

// Bound callees
void __fastcall Path_JoinParts(
    char *destination, const char *root, const char *first,
    const char *second, const char *name, const char *extension); // RVA 0x3f730

// Unbound callee (recorded in missing_bindings)
void __fastcall RedSmk_PlayMovie(
    const char *path, int unusedArg1, int unusedArg2); // RVA 0x18b8f0

// Unbound retail string constants (recorded in missing_bindings)
extern const char g_shellSmkExt[];                // RVA 0x20d568 (".smk")
extern const char g_shellEmptySubdir[];           // RVA 0x20d570 ("")
extern const char g_shellDirName[];               // RVA 0x20d574 ("shell")
extern const char g_shellCubeInMovie[];           // RVA 0x20e9a8 ("cube_in")
extern const char g_shellCube03EnterMovie[];      // RVA 0x20e9b0 ("cube03")
extern const char g_shellCube02EnterMovie[];      // RVA 0x20e9b8 ("cube02")
extern const char g_shellCubeUp2ToMainMovie[];    // RVA 0x20e9c0 ("cube_up2")
extern const char g_shellCube05SubAToMainMovie[]; // RVA 0x20e9cc ("cube05")
extern const char g_shellCube05SubBToMainMovie[]; // RVA 0x20e9d4 ("cube05")
extern const char g_shellCube04ToMainMovie[];     // RVA 0x20e9dc ("cube04")
extern const char g_shellCube02ExitMovie[];       // RVA 0x20e9e4 ("cube02")
extern const char g_shellCube03ExitMovie[];       // RVA 0x20e9ec ("cube03")
extern const char g_shellCube05DeepBackMovie[];   // RVA 0x20e9f4 ("cube05")
extern const char g_shellCube04DeepMainMovie[];   // RVA 0x20e9fc ("cube04")
extern const char g_shellCube04ToDeepMovie[];     // RVA 0x20ea04 ("cube04")
extern const char g_shellCubeDn2BranchMovie[];    // RVA 0x20ea0c ("cube_dn2")
extern const char g_shellCubeUp2BranchMovie[];    // RVA 0x20ea18 ("cube_up2")
extern const char g_shellCube04BackMovie[];       // RVA 0x20ea24 ("cube04")
extern const char g_shellCube05ForwardMovie[];    // RVA 0x20ea2c ("cube05")
extern const char g_shellCube01OutroMovie[];      // RVA 0x20ea34 ("cube01")

} // extern "C"

static inline void Shell_PlayCubeMovie(const char *movieName) {
    char moviePath[256];
    Path_JoinParts(
        moviePath, g_gameDirectory,
        DR_STR(g_shellDirName, "shell"),
        DR_STR(g_shellEmptySubdir, ""),
        movieName,
        DR_STR(g_shellSmkExt, ".smk"));
    RedSmk_PlayMovie(moviePath, 0, 0);
}

extern "C" void __fastcall Shell_PlayCubeTransition() {
    if (headerSettings.transitionMode == 0x18) {
        Shell_PlayCubeMovie(DR_STR(g_shellCubeInMovie, "cube_in"));
        return;
    }

    if (headerSettings.transitionMode == 0x1a) {
        Shell_PlayCubeMovie(DR_STR(g_shellCube03EnterMovie, "cube03"));
    } else if (headerSettings.transitionMode == 0x1b) {
        Shell_PlayCubeMovie(DR_STR(g_shellCube02EnterMovie, "cube02"));
    } else if (headerSettings.transitionMode == 0x7) {
        if (headerSettings.currentScreen == 0x19) {
            Shell_PlayCubeMovie(DR_STR(g_shellCubeUp2ToMainMovie, "cube_up2"));
        } else if (headerSettings.currentScreen == 0x1d) {
            Shell_PlayCubeMovie(DR_STR(g_shellCube05SubAToMainMovie, "cube05"));
        } else if (headerSettings.currentScreen == 0x1e) {
            Shell_PlayCubeMovie(DR_STR(g_shellCube05SubBToMainMovie, "cube05"));
        } else {
            Shell_PlayCubeMovie(DR_STR(g_shellCube04ToMainMovie, "cube04"));
        }
    } else if (headerSettings.currentScreen == 0x1a) {
        Shell_PlayCubeMovie(DR_STR(g_shellCube02ExitMovie, "cube02"));
    } else if (headerSettings.currentScreen == 0x1b) {
        Shell_PlayCubeMovie(DR_STR(g_shellCube03ExitMovie, "cube03"));
    } else if (headerSettings.currentScreen == 0x21 && headerSettings.transitionMode == 0x19) {
        Shell_PlayCubeMovie(DR_STR(g_shellCube05DeepBackMovie, "cube05"));
    } else if (headerSettings.currentScreen == 0x21 && headerSettings.transitionMode == 0x7) {
        Shell_PlayCubeMovie(DR_STR(g_shellCube04DeepMainMovie, "cube04"));
    } else if (headerSettings.currentScreen == 0x19 && headerSettings.transitionMode == 0x21) {
        Shell_PlayCubeMovie(DR_STR(g_shellCube04ToDeepMovie, "cube04"));
    } else if (headerSettings.currentScreen == 0x19 && headerSettings.transitionMode == 0x20) {
        Shell_PlayCubeMovie(DR_STR(g_shellCubeDn2BranchMovie, "cube_dn2"));
    } else if (headerSettings.currentScreen == 0x20 && headerSettings.transitionMode == 0x19) {
        Shell_PlayCubeMovie(DR_STR(g_shellCubeUp2BranchMovie, "cube_up2"));
    } else if (headerSettings.transitionMode < headerSettings.currentScreen) {
        Shell_PlayCubeMovie(DR_STR(g_shellCube04BackMovie, "cube04"));
    } else {
        Shell_PlayCubeMovie(DR_STR(g_shellCube05ForwardMovie, "cube05"));
    }

    Shell_PlayCubeMovie(DR_STR(g_shellCube01OutroMovie, "cube01"));
}

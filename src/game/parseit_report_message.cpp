// GOG 2.1.0.46 decoded engine RVA 0x1ef70. Original name and return type unknown.
// Callers provide message in ECX and selector in EDX, and do not consume EAX.
#include "game_report.h"
#include "game_error.h"
extern "C" {
extern const char g_parseItFile186[], g_parseItFormat186[];
extern const char g_parseItFile191[], g_parseItFormat191[];
extern const char g_parseItFile196[], g_parseItFormat196[];
extern const char g_parseItFile201[], g_parseItFormat201[];
void __fastcall provisional_sub_1ef70(const char *message, int selector) {
    switch (selector) {
    case 0:
        g_reportFile = g_parseItFile186;
        g_reportLine = 186;
        Game_Report(2, g_parseItFormat186, message);
        break;
    case 1:
        g_reportFile = g_parseItFile191;
        g_reportLine = 191;
        Game_Report(1, g_parseItFormat191, message);
        break;
    case 2:
        g_errorFile = g_parseItFile196;
        g_errorLine = 196;
        Game_Error(4, g_parseItFormat196, message);
        break;
    default:
        g_reportFile = g_parseItFile201;
        g_reportLine = 201;
        Game_Report(4, g_parseItFormat201, message);
        break;
    }
}
}

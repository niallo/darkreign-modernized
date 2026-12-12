// LP64 override for src/net_round_init.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x193810..0x1938a8 (152 bytes).
// ActivLink/Net_round.c (line 101 diagnostic context): NetRound_Init.
// Legacy binding: @provisional_sub_193810@0.

#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

extern "C" {

extern const char g_netRoundSourcePath[];   // RVA 0x2113d8: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c"
extern const char g_netRoundInitMsg[];      // RVA 0x2113c8: "NetRoundInit!"

extern int enabled;                         // RVA 0x2113c4
extern int rounds;                          // RVA 0x314128
extern int g_netRoundQuitPending;           // RVA 0x314a50
extern int g_netRoundQuitRunMode;           // RVA 0x315918
extern int g_netRoundTimedOut[8];           // RVA 0x3148e0
extern int g_netRoundFutureReceived[8];     // RVA 0x314898
extern int g_netRoundCurrentReceived[8];    // RVA 0x314a30

extern unsigned int round_sum;             // RVA 0x3148d8
extern unsigned int round_min;             // RVA 0x314a2c
extern unsigned int round_max;             // RVA 0x314908
extern unsigned int net_sum;               // RVA 0x314904
extern unsigned int net_min;               // RVA 0x3149fc
extern unsigned int net_max;               // RVA 0x314a28

void __fastcall Net_StartThread();          // RVA 0x18d190 (legacy: @provisional_sub_18d190@0)

void __fastcall NetRound_Init()
{
    g_reportFile = DR_STR(g_netRoundSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c");
    g_reportLine = 101;
    Game_Report(0x8000, DR_STR(g_netRoundInitMsg, "NetRoundInit!"));

    rounds = 1;
    enabled = 1;
    g_netRoundQuitPending = 0;
    g_netRoundQuitRunMode = 0;

    memset(g_netRoundTimedOut, 0, sizeof(g_netRoundTimedOut));
    memset(g_netRoundFutureReceived, 0, sizeof(g_netRoundFutureReceived));
    memset(g_netRoundCurrentReceived, 0, sizeof(g_netRoundCurrentReceived));

    round_sum = 0;
    round_min = 0xffffffffU;
    round_max = 0;
    net_sum = 0;
    net_min = 0xffffffffU;
    net_max = 0;

    Net_StartThread();
}

}

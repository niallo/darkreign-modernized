// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x193be0..0x193ce2 (258 bytes).
// Queue symbol: provisional_sub_193be0 (ActivLink/Net_round.c, lines 291 and 300).
// Compiled with profile vc42-omit-frame-pointer (retail omits EBP frame).

#include "game_report.h"
#include "retail_strings.h"

extern "C" {

extern const char g_netRoundSourcePath[];   /* RVA 0x2113d8: "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c" */
extern const char g_netRoundWorstPingFmt[]; /* RVA 0x211504: "Worst ping is %g" */
extern const char g_netRoundIntervalFmt[];  /* RVA 0x2114d4: "Round Interval: %d ms [%d ms] (%g rounds/sec)" */

extern int g_netRoundRawIntervalMs;         /* RVA 0x31412c: unclamped computed round interval (ms) */
extern int g_netRoundIntervalMs;            /* RVA 0x315920: clamped round interval (ms) */

int __fastcall NetSlot_IsPlayer(int slot);         /* RVA 0x18ff00 */
int __fastcall NetSlot_GetPlayerLatency(int slot); /* RVA 0x190680 */
int __fastcall NetSession_GetPlayerCount(void);    /* RVA 0x193020 */

void __fastcall NetRound_CalculateInterval(void)
{
    double worstPing = 0.0;
    int slot;
    int rawInterval;
    int interval;

    for (slot = 0; slot < 8; ++slot) {
        if (NetSlot_IsPlayer(slot)) {
            if (NetSlot_GetPlayerLatency(slot) >= worstPing) {
                worstPing = NetSlot_GetPlayerLatency(slot);
            }
        }
    }

    g_reportFile = DR_STR(g_netRoundSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c");
    g_reportLine = 291;
    Game_Report(
        0x8000,
        DR_STR(g_netRoundWorstPingFmt, "Worst ping is %g"),
        worstPing);

    rawInterval = (int)(worstPing * ((NetSession_GetPlayerCount() / 4) + 2));
    g_netRoundRawIntervalMs = rawInterval;
    interval = (rawInterval > 100) ? rawInterval : 100;
    if (interval >= 3000) {
        interval = 3000;
    }
    g_netRoundIntervalMs = interval;

    g_reportFile = DR_STR(g_netRoundSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c");
    g_reportLine = 300;
    Game_Report(
        0x1000,
        DR_STR(g_netRoundIntervalFmt, "Round Interval: %d ms [%d ms] (%g rounds/sec)"),
        g_netRoundIntervalMs,
        rawInterval,
        1000.0 / (double)g_netRoundIntervalMs);
}

}

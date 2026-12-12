// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x194300..0x19447a (378 bytes).
// Provisional symbol: provisional_sub_194300 (Net_round.c:668..717).
// Clean-room ordinary C++ reconstruction of NetRound_ReceiveRound.

#include "retail_strings.h"

typedef unsigned short NetPlayerId;

struct NetRoundData {
    unsigned int words[59];
};

extern "C" {

extern const char *g_reportFile;
extern int g_reportLine;
extern const char source_path[];
extern const char g_netRoundUnknownPlayerMsg[];
extern const char g_netRoundOldRoundMsg[];
extern const char g_netRoundCurrentTwiceMsg[];
extern const char g_netRoundFutureTwiceMsg[];
extern const char g_netRoundBadRoundMsg[];

extern unsigned int rounds;
extern NetRoundData g_netRoundCurrentData[8];
extern int g_netRoundFutureReceived[8];
extern int g_netRoundCurrentReceived[8];
extern NetRoundData g_netRoundFutureData[8];

int __fastcall NetSlot_FindPlayerSlot(NetPlayerId playerId);
void __cdecl Game_Report(int flags, const char *fmt, ...);

#define NET_ROUND_CONTEXT(line) \
    (g_reportFile = DR_STR(source_path, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_round.c"), \
     g_reportLine = (line))

void __fastcall NetRound_ReceiveRound(NetPlayerId playerId, unsigned int round, const NetRoundData *data) {
    int slot = NetSlot_FindPlayerSlot(playerId);
    if (slot == -1) {
        // Retail Net_round.c:668 passes no vararg for "%d" in the format string.
        NET_ROUND_CONTEXT(668);
        Game_Report(0x2, DR_STR(g_netRoundUnknownPlayerMsg, "Received Round %d from unknown player"));
        return;
    }

    if (round < rounds) {
        NET_ROUND_CONTEXT(675);
        Game_Report(0x8000, DR_STR(g_netRoundOldRoundMsg, "Received old round from %d"), slot);
        return;
    }

    if (round == rounds) {
        if (g_netRoundCurrentReceived[slot]) {
            NET_ROUND_CONTEXT(687);
            Game_Report(0x8000, DR_STR(g_netRoundCurrentTwiceMsg, "Received current round twice"));
            return;
        }
        g_netRoundCurrentReceived[slot] = 1;
        g_netRoundCurrentData[slot] = *data;
        return;
    }

    if ((int)(rounds - round) == -1) {
        if (g_netRoundFutureReceived[slot]) {
            NET_ROUND_CONTEXT(705);
            Game_Report(0x8000, DR_STR(g_netRoundFutureTwiceMsg, "Received future round twice"));
            return;
        }
        g_netRoundFutureReceived[slot] = 1;
        g_netRoundFutureData[slot] = *data;
        return;
    }

    NET_ROUND_CONTEXT(717);
    Game_Report(0x1, DR_STR(g_netRoundBadRoundMsg, "Received Bad Round %d from %d [me=%d]"), round, slot, rounds);
}

}

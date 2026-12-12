// LP64 override for src/net_submit_team_scores.cpp (RVA [0x18f940, 0x18fd8a)).
// Replaces detached team_storage_3613b0 (i386 stride 628) with LP64 g_teamData[team].unknown210.

#include "team_data.h"

extern "C" {
extern const char g_netPortAssertFile[];
extern const char *g_reportFile;
extern int g_reportLine;
extern void *net_context_20f4f0;
extern const char text_2108fc[], text_210910[], text_210920[], text_210930[];
extern const char text_210940[], text_210950[], text_210960[], text_210970[];
extern const char text_21097c[], text_21098c[];
int __fastcall NetSlot_IsPlayer(int);
const char *__fastcall NetSlot_GetPlayerName(int);
signed char __fastcall NetSlot_GetTeam(int);
unsigned short __fastcall NetSlot_ReadPlayerId(int);
int __cdecl report_score_begin_19f82c(void *, int);
int __cdecl report_score_field_19f826(void *, unsigned short, int, int);
int __cdecl report_score_end_19f820(void *);
int __fastcall Net_CheckResult(int, const char *, const char *, int);
void __cdecl Game_Report(int, const char *, ...);
}

static inline int team_field(int slot, int offset) {
    int teamIdx = NetSlot_GetTeam(slot);
    if (teamIdx < 0 || teamIdx >= 9 || offset < 0 || offset + 4 > 0x3c) {
        return 0;
    }
    return *reinterpret_cast<int *>(g_teamData[teamIdx].unknown210 + offset);
}

static inline void report_at(int line) {
    g_reportFile = g_netPortAssertFile;
    g_reportLine = line;
}

extern "C" void __fastcall provisional_Net_c_routine_at_0x18f940() {
    int ranks[8];
    int i;
    int result;
    for (i = 0; i < 8; ++i) {
        if (NetSlot_IsPlayer(i)) {
            int rank = 1;
            for (int j = 0; j < 8; ++j) {
                if (NetSlot_IsPlayer(j) && j != i) {
                    if ((team_field(i, 44) == 0 && team_field(j, 44) != 0) ||
                        team_field(i, 24) < team_field(j, 24))
                        ++rank;
                }
            }
            report_at(2398);
            Game_Report(4096, text_21098c, NetSlot_GetPlayerName(i), rank);
            ranks[i] = rank;
        }
    }
    result = report_score_begin_19f82c(net_context_20f4f0, 0);
    if (!Net_CheckResult(result, text_21097c, g_netPortAssertFile, 2405)) return;
    for (i = 0; i < 8; ++i) {
        if (NetSlot_IsPlayer(i)) {
            report_at(2414);
            Game_Report(4, text_210970, NetSlot_GetPlayerName(i));
            report_at(2416);
            Game_Report(4, text_210960, team_field(i, 24));
            result = report_score_field_19f826(net_context_20f4f0,
                    NetSlot_ReadPlayerId(i), 0x1101, team_field(i, 24));
            if (!Net_CheckResult(result, text_210950, g_netPortAssertFile, 2418)) return;
            report_at(2423);
            Game_Report(4, text_210940, ranks[i]);
            result = report_score_field_19f826(net_context_20f4f0,
                    NetSlot_ReadPlayerId(i), 0x1103, ranks[i]);
            if (!Net_CheckResult(result, text_210950, g_netPortAssertFile, 2425)) return;
            report_at(2430);
            Game_Report(4, text_210930, team_field(i, 0));
            result = report_score_field_19f826(net_context_20f4f0,
                    NetSlot_ReadPlayerId(i), 0x1104, team_field(i, 0));
            if (!Net_CheckResult(result, text_210950, g_netPortAssertFile, 2432)) return;
            report_at(2437);
            Game_Report(4, text_210920, team_field(i, 0));
            result = report_score_field_19f826(net_context_20f4f0,
                    NetSlot_ReadPlayerId(i), 0x1105, team_field(i, 8));
            if (!Net_CheckResult(result, text_210950, g_netPortAssertFile, 2439)) return;
            report_at(2444);
            Game_Report(4, text_210910, team_field(i, 44));
            result = report_score_field_19f826(net_context_20f4f0,
                    NetSlot_ReadPlayerId(i), 0x1106, team_field(i, 44));
            if (!Net_CheckResult(result, text_210950, g_netPortAssertFile, 2446)) return;
        }
    }
    result = report_score_end_19f820(net_context_20f4f0);
    Net_CheckResult(result, text_2108fc, g_netPortAssertFile, 2455);
}

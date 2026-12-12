// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_session.c: NetSession_JoinServerLobby [0x190d10, 0x190d5b) (75 B)
// Queue symbol: provisional_sub_190d10
// Profile: vc42-squad

#include "retail_strings.h"

struct ActivList;

extern "C" {

extern const char *g_reportFile;                  // RVA 0x327608 (.data)
extern int g_reportLine;                          // RVA 0x32772c (.data)
extern char g_netSessionSourcePath[];             // RVA 0x210b6c ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c")
extern char g_netSessionJoinServerLobbyMsg[];     // RVA 0x210c58 ("NET_SESSION_join_serverlobby")

extern ActivList g_netSessionPlayerList;          // RVA 0x3140e8 (.data)
extern ActivList g_netSessionEnumPlayerList;      // RVA 0x314108 (.data)
extern ActivList g_netSessionEnumList;            // RVA 0x313f10 (.data)

void __cdecl Game_Report(int flags, const char *fmt, ...); // RVA 0x61c90
void __fastcall ActivList_Clear(ActivList *list);          // RVA 0x195be0
int __fastcall NetSession_Connect(void *session);          // RVA 0x193200

int __fastcall NetSession_JoinServerLobby(void) {
    g_reportFile = DR_STR(g_netSessionSourcePath, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_session.c");
    g_reportLine = 341;
    Game_Report(0x8000, DR_STR(g_netSessionJoinServerLobbyMsg, "NET_SESSION_join_serverlobby"));

    ActivList_Clear(&g_netSessionPlayerList);
    ActivList_Clear(&g_netSessionEnumPlayerList);
    ActivList_Clear(&g_netSessionEnumList);

    return NetSession_Connect(0);
}

}

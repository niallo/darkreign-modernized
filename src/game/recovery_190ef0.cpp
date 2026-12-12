// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_session.c: NetSession_MarkLaunched [0x190ef0, 0x190f05) (21 B)
// Profile: vc42-squad

extern "C" {

extern int g_netSessionState;          // RVA 0x314120 (.data)
extern int g_netSessionPlayersChanged; // RVA 0x313f20 (.data)

void __fastcall NetSession_MarkLaunched(void) {
    g_netSessionState = 1;
    g_netSessionPlayersChanged = 0;
}

}

// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_session.c: Net_SetPlayerName [0x191d20, 0x191d32) (18 B)
// Profile: vc42-squad

extern "C" {

extern char g_netSessionLocalPlayerName[16]; // RVA 0x313fc0 (.data)
#ifndef DR_PORT_NATIVE

__declspec(dllimport) char * __cdecl strncpy(char *dst, const char *src, unsigned int count); // RVA 0x3686e4 (.idata)
#endif

void __fastcall Net_SetPlayerName(const char *name) {
    strncpy(g_netSessionLocalPlayerName, name, 16);
}

}

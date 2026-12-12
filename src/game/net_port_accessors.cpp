#include "net_ports.h"

extern "C" {
extern NetPortRecord g_netPorts[32];
extern int g_netPortCount;
extern const char g_netPortAssertFile[] = "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c";
extern const char g_netPortValidCondition[] = "NET_PORT_valid(port)";
void __fastcall Game_Assert(int line, const char *file, const char *condition);

int __fastcall NetPort_IsValid(int port) {
    int count = g_netPortCount;
    return port >= count ? 0 : 1;
}

const char *__fastcall NetPort_GetName(int port) {
    if (!NetPort_IsValid(port))
        Game_Assert(822, g_netPortAssertFile, g_netPortValidCondition);
    return g_netPorts[port].name;
}

unsigned __fastcall NetPort_GetId(int port) {
    if (!NetPort_IsValid(port))
        Game_Assert(833, g_netPortAssertFile, g_netPortValidCondition);
    return g_netPorts[port].id;
}

NetPortRecord g_netPorts[32];
int g_netPortCount;
}

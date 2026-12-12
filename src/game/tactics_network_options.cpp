#include "win32_shims/windows.h"
#include <string.h>

extern "C" {
extern char g_tacticsProfilePath[256];
extern const char g_tacticsProfileEmpty[];
char *__fastcall String_CopyBounded(char *, const char *, unsigned);
void __fastcall NetPort_Select(int mode);
int __fastcall NetPort_IsValid(int index);
const char *__fastcall NetPort_GetName(int index);
unsigned __fastcall NetPort_GetId(int index);

extern unsigned g_tacticsSerialPort;
extern unsigned g_tacticsSerialBaud;

unsigned g_modemPort;
char g_modemInitString[64];
int g_modemToneDial;

extern const char g_serialDefaultPortName[] = "COM1";
extern const char g_serialPortKey[] = "Port";
extern const char g_serialPortSection[] = "MultiPlayer.Serial";
extern const char g_serialBaudKey[] = "Baud";
extern const char g_serialBaudSection[] = "MultiPlayer.Serial";

extern const char g_modemDefaultPortName[] = "Modem";
extern const char g_modemPortKey[] = "Port";
extern const char g_modemPortSection[] = "MultiPlayer.Modem";
extern const char g_modemDefaultInit[] = "ATZ";
extern const char g_modemInitKey[] = "InitString";
extern const char g_modemInitSection[] = "MultiPlayer.Modem";
extern const char g_modemDefaultDial[] = "TONE";
extern const char g_modemDialKey[] = "DialMethod";
extern const char g_modemDialSection[] = "MultiPlayer.Modem";
extern const char g_modemToneUpper[] = "TONE";
extern const char g_modemToneTitle[] = "Tone";
extern const char g_modemToneLower[] = "tone";

void __fastcall Tactics_ReadMultiplayerOptions()
{
    char value[64];
    g_tacticsSerialPort = 0;

    if (!GetPrivateProfileStringA(g_serialPortSection, g_serialPortKey, g_tacticsProfileEmpty,
                                  value, sizeof(value), g_tacticsProfilePath))
        String_CopyBounded(value, g_serialDefaultPortName, sizeof(value));

    NetPort_Select(3);
    for (int i = 0; NetPort_IsValid(i); ++i) {
        if (strcmp(NetPort_GetName(i), value) == 0) {
            g_tacticsSerialPort = NetPort_GetId(i);
            break;
        }
    }

    int baud = static_cast<int>(GetPrivateProfileIntA(g_serialBaudSection, g_serialBaudKey, 38400, g_tacticsProfilePath));
    int result;
    if (baud < 0)
        result = 0;
    else if (baud > 256000)
        result = 256000;
    else
        result = baud;
    g_tacticsSerialBaud = result;
}

void __fastcall Tactics_ReadNetworkOptions()
{
    char value[64];
    g_modemPort = 0x8000;

    if (!GetPrivateProfileStringA(g_modemPortSection, g_modemPortKey, g_tacticsProfileEmpty,
                                  value, sizeof(value), g_tacticsProfilePath))
        String_CopyBounded(value, g_modemDefaultPortName, sizeof(value));

    NetPort_Select(2);
    for (int i = 0; NetPort_IsValid(i); ++i) {
        if (strcmp(NetPort_GetName(i), value) == 0) {
            g_modemPort = NetPort_GetId(i);
            break;
        }
    }

    if (!GetPrivateProfileStringA(g_modemInitSection, g_modemInitKey, g_tacticsProfileEmpty,
                                  g_modemInitString, sizeof(g_modemInitString), g_tacticsProfilePath))
        String_CopyBounded(g_modemInitString, g_modemDefaultInit, sizeof(g_modemInitString));

    if (!GetPrivateProfileStringA(g_modemDialSection, g_modemDialKey, g_tacticsProfileEmpty,
                                  value, sizeof(value), g_tacticsProfilePath))
        String_CopyBounded(value, g_modemDefaultDial, sizeof(value));

    if (memcmp(value, g_modemToneUpper, sizeof(g_modemToneUpper)) == 0 ||
        memcmp(value, g_modemToneTitle, sizeof(g_modemToneTitle)) == 0 ||
        memcmp(value, g_modemToneLower, sizeof(g_modemToneLower)) == 0)
        g_modemToneDial = 1;
    else
        g_modemToneDial = 0;
}

}

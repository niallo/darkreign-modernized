// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x46910, 0x4696a) (90 bytes).
// Writes multiplayer modem settings (Port, InitString, DialMethod) to the
// [MultiPlayer.Modem] section of g_tacticsProfilePath.
// Called from 0x56b5a8, 0x56b6a8, 0x56b84f, 0x56bdbc, and 0x56c54f.
// Original function name (@Tactics_SaveModemSettings@12) remains provisional.
#include "win32_shims/windows.h"
#include "retail_strings.h"

extern "C" {
extern char g_tacticsProfilePath[256];

extern const char g_saveModemPortKey[];           // 0x1d6f58: "Port"
extern const char g_saveModemPortSection[];       // 0x1d6f60: "MultiPlayer.Modem"
extern const char g_saveModemInitStringKey[];     // 0x1d6f74: "InitString"
extern const char g_saveModemInitStringSection[]; // 0x1d6f80: "MultiPlayer.Modem"
extern const char g_saveModemDialToneValue[];     // 0x1d6f94: "TONE"
extern const char g_saveModemDialPulseValue[];    // 0x1d6f9c: "PULSE"
extern const char g_saveModemDialMethodKey[];     // 0x1d6fa4: "DialMethod"
extern const char g_saveModemDialMethodSection[]; // 0x1d6fb0: "MultiPlayer.Modem"

void __fastcall Tactics_SaveModemSettings(const char *port, const char *initString, int toneDial)
{
    WritePrivateProfileStringA(
        DR_STR(g_saveModemPortSection, "MultiPlayer.Modem"),
        DR_STR(g_saveModemPortKey, "Port"),
        port,
        g_tacticsProfilePath);

    WritePrivateProfileStringA(
        DR_STR(g_saveModemInitStringSection, "MultiPlayer.Modem"),
        DR_STR(g_saveModemInitStringKey, "InitString"),
        initString,
        g_tacticsProfilePath);

    WritePrivateProfileStringA(
        DR_STR(g_saveModemDialMethodSection, "MultiPlayer.Modem"),
        DR_STR(g_saveModemDialMethodKey, "DialMethod"),
        toneDial ? DR_STR(g_saveModemDialToneValue, "TONE") : DR_STR(g_saveModemDialPulseValue, "PULSE"),
        g_tacticsProfilePath);
}
}

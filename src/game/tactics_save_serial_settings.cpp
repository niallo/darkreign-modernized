// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA [0x468c0, 0x4690f) (79 bytes).
// Existing symbol: @Tactics_SaveSerialSettings@8.
// Writes multiplayer serial settings (Port, Baud) to the [MultiPlayer.Serial]
// section of g_tacticsProfilePath, formatting baudRate with _itoa(..., 10).

#include <stdlib.h>
#include "win32_shims/windows.h"

#include "retail_strings.h"

extern "C" {
extern char g_tacticsProfilePath[256];            // 0x21a680

extern const char g_saveSerialPortKey[];          // 0x1d6f20: "Port"
extern const char g_saveSerialPortSection[];      // 0x1d6f28: "MultiPlayer.Serial"
extern const char g_saveSerialBaudKey[];          // 0x1d6f3c: "Baud"
extern const char g_saveSerialBaudSection[];      // 0x1d6f44: "MultiPlayer.Serial"

void __fastcall Tactics_SaveSerialSettings(const char *port, int baudRate) {
    char baudText[20];

    WritePrivateProfileStringA(
        DR_STR(g_saveSerialPortSection, "MultiPlayer.Serial"),
        DR_STR(g_saveSerialPortKey, "Port"),
        port,
        g_tacticsProfilePath);

    _itoa(baudRate, baudText, 10);

    WritePrivateProfileStringA(
        DR_STR(g_saveSerialBaudSection, "MultiPlayer.Serial"),
        DR_STR(g_saveSerialBaudKey, "Baud"),
        baudText,
        g_tacticsProfilePath);
}
}

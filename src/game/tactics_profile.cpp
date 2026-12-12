#include "win32_shims/windows.h"

extern "C" {
char g_tacticsProfilePath[256];
extern const char g_tacticsProfileEmpty[] = "";
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
}

extern "C" int __fastcall Tactics_ReadProfileString(const char *section, const char *key,
                                                     const char *fallback, char *destination,
                                                     unsigned capacity) {
    if (!GetPrivateProfileStringA(section, key, g_tacticsProfileEmpty, destination,
                                  capacity, g_tacticsProfilePath)) {
        String_CopyBounded(destination, fallback, capacity);
    }
    return 1;
}

extern "C" int __fastcall Tactics_ReadProfileInt(const char *section, const char *key,
                                                  int fallback, int low, int high) {
    int value = GetPrivateProfileIntA(section, key, fallback, g_tacticsProfilePath);
    if (value < low)
        return low;
    if (value <= high)
        high = value;
    return high;
}

extern "C" {
extern unsigned g_reportOptions;
char g_traceSingleCharacterKey[] = "DisplaySingleCharacter";
char g_traceSingleCharacterSection[] = "Logging.Verbosity";
char g_traceWordErrorKey[] = "DisplayWordError";
char g_traceWordErrorSection[] = "Logging.Verbosity";
char g_traceErrorFilenameKey[] = "DisplayErrorFilename";
char g_traceErrorFilenameSection[] = "Logging.Verbosity";
char g_traceErrorLineKey[] = "DisplayErrorLine";
char g_traceErrorLineSection[] = "Logging.Verbosity";
char g_traceTimeKey[] = "DisplayTime";
char g_traceTimeSection[] = "Logging.Verbosity";
char g_traceAsciiKey[] = "DisplayASCII";
char g_traceAsciiSection[] = "Logging.Verbosity";
}

static inline int clampTraceFlag(int value) {
    int flag;
    if (value < 0) {
        flag = 0;
    } else if (value > 1) {
        flag = 1;
    } else {
        flag = value;
    }
    return flag;
}

extern "C" void __fastcall Tactics_ReadTraceOptions() {
    unsigned &options = g_reportOptions;
    options = 0;
    if (clampTraceFlag(GetPrivateProfileIntA(g_traceSingleCharacterSection, g_traceSingleCharacterKey, 0, g_tacticsProfilePath)))
        options |= 1;
    if (clampTraceFlag(GetPrivateProfileIntA(g_traceWordErrorSection, g_traceWordErrorKey, 0, g_tacticsProfilePath)))
        options |= 2;
    if (clampTraceFlag(GetPrivateProfileIntA(g_traceErrorFilenameSection, g_traceErrorFilenameKey, 0, g_tacticsProfilePath)))
        options |= 4;
    if (clampTraceFlag(GetPrivateProfileIntA(g_traceErrorLineSection, g_traceErrorLineKey, 0, g_tacticsProfilePath)))
        options |= 8;
    if (clampTraceFlag(GetPrivateProfileIntA(g_traceTimeSection, g_traceTimeKey, 0, g_tacticsProfilePath)))
        options |= 16;
    if (clampTraceFlag(GetPrivateProfileIntA(g_traceAsciiSection, g_traceAsciiKey, 0, g_tacticsProfilePath)))
        options |= 32;
    if (!options) options = 0xff;
}

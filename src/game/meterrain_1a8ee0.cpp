#include <stdarg.h>
#include <stdio.h>

#include "editor_string.h"

// GOG 2.1.0.46 DKREIGN.EXE [0x1a8ee0, 0x1a8f6a) (138 bytes; plus 18-byte VC4.2
// EH handler/unwind tail at [0x1a8f6a, 0x1a8f7c)).
//
// Bound in config/bindings.json as _Localize_FormatString (legacy queue name:
// _meterrain_helper_02). Looks up a localized format string via Text_LookUp,
// formats the variadic arguments into a 512-byte heap buffer with vsprintf,
// assigns the result into *out via EditorString::operator=(const char *),
// destroys the temporary returned EditorString, and frees the buffer.

extern "C" const char *__fastcall Text_LookUp(
    const char *key,
    int reportMissing,
    const char *fallback
);

extern "C" void __cdecl Localize_FormatString(
    const char *key,
    EditorString *out,
    const char *defaultFmt,
    ...
) {
    char *buffer = new char[512];
    const char *format = Text_LookUp(key, 1, defaultFmt);
    va_list args;
    va_start(args, defaultFmt);
    vsprintf(buffer, format, args);
    va_end(args);
    *out = buffer;
    if (buffer != 0) {
        delete[] buffer;
    }
}

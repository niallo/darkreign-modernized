// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x5490, 0x54c1) (49 bytes).
// Existing semantic binding: _Debug_Log (legacy aliases: _provisional_DebugLog_5490, _provisional_sub_5490).

#include <stdarg.h>
#include <stdio.h>

extern "C" void __fastcall IgiDisp_AddMessage(const char *text);

extern "C" void __cdecl Debug_Log(const char *format, ...) {
    char message[200];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(message, format, arguments);
    va_end(arguments);
    IgiDisp_AddMessage(message);
}

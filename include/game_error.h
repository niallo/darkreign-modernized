#pragma once

#ifdef __cplusplus
extern "C" {
#endif
extern const char *g_errorFile;
extern int g_errorLine;

// The failure wrappers forward EAX. The original return type is unknown.
unsigned __cdecl Game_Error(int category, const char *format, ...);
#ifdef __cplusplus
}
#endif

#pragma once

#ifdef __cplusplus
extern "C" {
#endif
extern const char *g_reportFile;
extern int g_reportLine;
unsigned char __cdecl Game_Report(int category, const char *format, ...);
#ifdef __cplusplus
}
#endif

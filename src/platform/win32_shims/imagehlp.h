#ifndef DR_PORT_WIN32_SHIM_IMAGEHLP_H
#define DR_PORT_WIN32_SHIM_IMAGEHLP_H

#include "windows.h"

#ifdef __cplusplus
extern "C" {
#endif

DWORD UnDecorateSymbolName(LPCSTR DecoratedName, LPSTR UnDecoratedName, DWORD UndecoratedLength, DWORD Flags);

#ifdef __cplusplus
}
#endif

#endif /* DR_PORT_WIN32_SHIM_IMAGEHLP_H */

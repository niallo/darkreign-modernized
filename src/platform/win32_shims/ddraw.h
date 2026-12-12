#ifndef DR_PORT_WIN32_SHIM_DDRAW_H
#define DR_PORT_WIN32_SHIM_DDRAW_H

#include "windows.h"

#ifndef DD_OK
#define DD_OK 0
#define DDERR_NOT8BITCOLOR      ((HRESULT)0x88760190u)
#define DDERR_SURFACELOST       ((HRESULT)0x887601C2u)
#define DDERR_WASSTILLDRAWING   ((HRESULT)0x8876021Cu)
#define DDSCL_NORMAL            0x00000008u
#define DDBLT_WAIT              0x01000000u
#endif

typedef struct _DDSCAPS {
    DWORD dwCaps;
} DDSCAPS;

typedef struct _DDPIXELFORMAT {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwFourCC;
    DWORD dwRGBBitCount;
    DWORD dwRBitMask;
    DWORD dwGBitMask;
    DWORD dwBBitMask;
    DWORD dwRGBAlphaBitMask;
} DDPIXELFORMAT;

typedef struct _DDSURFACEDESC {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwHeight;
    DWORD dwWidth;
    LONG  lPitch;
    DWORD dwBackBufferCount;
    DWORD dwMipMapCount;
    DWORD dwAlphaBitDepth;
    DWORD dwReserved;
    LPVOID lpSurface;
    DWORD ddfx[4];
    DDPIXELFORMAT ddpfPixelFormat;
    DDSCAPS ddsCaps;
} DDSURFACEDESC;

typedef struct IDirectDraw IDirectDraw;
typedef struct IDirectDraw2 IDirectDraw2;
typedef struct IDirectDrawSurface IDirectDrawSurface;
typedef struct IDirectDrawSurface2 IDirectDrawSurface2;
typedef struct IDirectDrawPalette IDirectDrawPalette;
typedef struct IDirectDrawClipper IDirectDrawClipper;

#endif /* DR_PORT_WIN32_SHIM_DDRAW_H */

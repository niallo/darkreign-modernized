// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1ac1e0, 0x1ac304) (292 bytes).
// Source unit: D:\Dev\Projects\DarkReign\IfTactics\TiDesktop.cpp
// Provisional symbol: provisional_sub_1ac1e0 (vtable slot at RVA 0x1b3810)
// Semantic symbol: TiDesktop::Present (?Present@TiDesktop@@UAEXXZ)
// Compiler profile: vc42-squad

#include "retail_strings.h"

extern "C" {
extern int g_monochromeActive;
extern const char *g_desktopSpinnerChars;
extern unsigned int g_desktopSpinnerIndex;
extern unsigned long g_desktopLastFrameTime;
extern unsigned int g_desktopAvgFrameMs;
extern char g_desktopEmptyControlName[];
extern char g_desktopEmptyControlType[];
extern char g_desktopMonochromeStatusFmt[];

__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...);

void __cdecl Mono_PutChar(int x, int y, char ch);
void __cdecl Monochrome_WriteAt(int x, int y, const char *text);
void __fastcall provisional_sub_672d0(void); // Cursor_Advance (RVA 0x672d0)
void __fastcall BackBuffer_Present(void);
}

struct TiDesktopControl {
    unsigned char reserved00[0x2c]; // +0x00..+0x2b
    const char *name;               // +0x2c
    unsigned char reserved30[0x08]; // +0x30..+0x37
    const char *typeName;           // +0x38
};

struct TiDesktop {
    virtual void Present();

    unsigned char reserved04[0x84];     // +0x04..+0x87
    TiDesktopControl *hoveredControl;   // +0x88
    unsigned char reserved8C[0x2c];     // +0x8c..+0xb7
    long mouseX;                        // +0xb8
    long mouseY;                        // +0xbc
    int reservedC0;                     // +0xc0
    int mouseButtons;                   // +0xc4
};

void TiDesktop::Present() {
    char statusBuffer[500];

    if (g_monochromeActive) {
        unsigned long now = timeGetTime();
        unsigned long delta = now - g_desktopLastFrameTime;
        g_desktopAvgFrameMs = (delta * 56 + g_desktopAvgFrameMs * 200) >> 8;
        g_desktopLastFrameTime = now;

        Mono_PutChar(78, 0, g_desktopSpinnerChars[g_desktopSpinnerIndex++]);
        g_desktopSpinnerIndex &= 3;

        const char *controlName = hoveredControl
            ? hoveredControl->name
            : DR_STR(g_desktopEmptyControlName, "");
        const char *controlType = hoveredControl
            ? hoveredControl->typeName
            : DR_STR(g_desktopEmptyControlType, "");

        sprintf(
            statusBuffer,
            DR_STR(g_desktopMonochromeStatusFmt, "%30s %c%c %6u fps %4d,%4d %20s"),
            controlType,
            (mouseButtons & 1) ? 'L' : ' ',
            (mouseButtons & 2) ? 'R' : ' ',
            1000U / g_desktopAvgFrameMs,
            mouseX,
            mouseY,
            controlName
        );
        Monochrome_WriteAt(0, 0, statusBuffer);
    }

    provisional_sub_672d0();
    BackBuffer_Present();
}

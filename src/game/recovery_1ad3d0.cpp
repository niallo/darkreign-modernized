// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1ad3d0, 0x1ad3f4) (36 bytes).
// Former queue name: provisional_sub_1ad3d0.
// Semantic name: UiLevelSlider::FormatLevel (descriptive; original spelling unknown).
// Formats *levelPtr (+0x108) into static buffer g_uiLevelValueBuf (RVA 0x3177f0)
// using "Level=%d" (RVA 0x2130d4) and returns the buffer pointer.

#include "retail_strings.h"

extern "C" {
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...); // RVA 0x368704
extern char g_uiLevelValueFormat[]; // RVA 0x2130d4 ("Level=%d")
extern char g_uiLevelValueBuf[];    // RVA 0x3177f0
}

struct UiLevelSlider {
    unsigned char pad00[0x108];
    int *levelPtr; // +0x108

    char *FormatLevel();
};

char *UiLevelSlider::FormatLevel() {
    sprintf(g_uiLevelValueBuf, DR_STR(g_uiLevelValueFormat, "Level=%d"), *levelPtr);
    return g_uiLevelValueBuf;
}

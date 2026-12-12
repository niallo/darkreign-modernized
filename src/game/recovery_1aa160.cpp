// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1aa160, 0x1aa184) (36 bytes).
// Former queue name: provisional_sub_1aa160.
// Semantic name: UiSecondaryValueSlider::FormatValue (descriptive; original spelling unknown).
// Formats *valuePtr (+0x138) into static buffer g_uiSecondaryValueBuf (RVA 0x317758)
// using "Val=%d" (RVA 0x212f20) and returns the buffer pointer.

#include "retail_strings.h"

extern "C" {
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...); // RVA 0x368704
extern char g_uiSecondaryValueFormat[]; // RVA 0x212f20 ("Val=%d")
extern char g_uiSecondaryValueBuf[];    // RVA 0x317758
}

struct UiSecondaryValueSlider {
    unsigned char pad00[0x138];
    int *valuePtr; // +0x138

    char *FormatValue();
};

char *UiSecondaryValueSlider::FormatValue() {
    sprintf(g_uiSecondaryValueBuf, DR_STR(g_uiSecondaryValueFormat, "Val=%d"), *valuePtr);
    return g_uiSecondaryValueBuf;
}

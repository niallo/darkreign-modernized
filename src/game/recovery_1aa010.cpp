// GOG 2.1.0.46 DKREIGN.EXE RVA [0x1aa010, 0x1aa034) (36 bytes).
// Former queue name: provisional_sub_1aa010.
// Semantic name: UiPrimaryValueSlider::FormatValue (descriptive; original spelling unknown).
// Formats *valuePtr (+0x138) into static buffer g_uiPrimaryValueBuf (RVA 0x317770)
// using "Val=%d" (RVA 0x212f18) and returns the buffer pointer.

#include "retail_strings.h"

extern "C" {
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...); // RVA 0x368704
extern char g_uiPrimaryValueFormat[]; // RVA 0x212f18 ("Val=%d")
extern char g_uiPrimaryValueBuf[];    // RVA 0x317770
}

struct UiPrimaryValueSlider {
    unsigned char pad00[0x138];
    int *valuePtr; // +0x138

    char *FormatValue();
};

char *UiPrimaryValueSlider::FormatValue() {
    sprintf(g_uiPrimaryValueBuf, DR_STR(g_uiPrimaryValueFormat, "Val=%d"), *valuePtr);
    return g_uiPrimaryValueBuf;
}

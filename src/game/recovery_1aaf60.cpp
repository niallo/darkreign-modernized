// Retail RVA: 0x1aaf60 (49 bytes, [0x1aaf60, 0x1aaf91))
// Provisional queue symbol: provisional_sub_1aaf60
// Semantic role: Formats UiCheckBox debug value string ("Val=TRUE" or "Val=FALSE") into a static buffer.

#include "retail_strings.h"

extern "C" {
    __declspec(dllimport) int __cdecl sprintf(char* buffer, const char* format, ...);
    extern char g_uiCheckBoxValueBuf[];
    extern const char g_strTrue[];
    extern const char g_strFalse[];
    extern const char g_strValFmt[];
}

class UiCheckBox {
public:
    unsigned char pad0[0x138];
    int* valuePtr;  // 0x138

    char* FormatDebugValue(void);
};

char* UiCheckBox::FormatDebugValue(void) {
    sprintf(
        g_uiCheckBoxValueBuf,
        DR_STR(g_strValFmt, "Val=%s"),
        *this->valuePtr ? DR_STR(g_strTrue, "TRUE") : DR_STR(g_strFalse, "FALSE")
    );
    return g_uiCheckBoxValueBuf;
}

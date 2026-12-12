// Retail RVA: 0x1a1ef0 (58 bytes, [0x1a1ef0, 0x1a1f2a))
// Provisional queue symbol: provisional_sub_1a1ef0
// Semantic role: Formats UIListBox debug status string ("Item=%d/%d Pos=%d,%d Sel:%d") into a static buffer.

#include "retail_strings.h"

extern "C" {
    __declspec(dllimport) int __cdecl sprintf(char* buffer, const char* format, ...);
    extern char g_uiListBoxStatusBuf[];
    extern const char g_strListBoxStatusFmt[];
}

class UIListBox {
public:
    unsigned char pad0[0x48];
    unsigned int flags;       // 0x48
    unsigned char pad1[0x08];
    int currentItem;          // 0x54
    unsigned char pad2[0x08];
    int itemCount;            // 0x60
    int scrollPosX;           // 0x64
    unsigned char pad3[0x34];
    int scrollPosY;           // 0x9c

    char* FormatDebugStatus(void);
};

char* UIListBox::FormatDebugStatus(void) {
    sprintf(
        g_uiListBoxStatusBuf,
        DR_STR(g_strListBoxStatusFmt, "Item=%d/%d Pos=%d,%d Sel:%d"),
        this->currentItem,
        this->itemCount,
        this->scrollPosX,
        this->scrollPosY,
        (this->flags & 0xc0) >> 6
    );
    return g_uiListBoxStatusBuf;
}

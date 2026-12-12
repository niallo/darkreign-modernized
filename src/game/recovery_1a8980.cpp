// Retail RVA: 0x1a8980 (23 bytes, [0x1a8980, 0x1a8997))
// Provisional queue symbol: provisional_sub_1a8980
// Semantic role: Frees an EditorBitmap's optional slot allocation and releases its bitmap resource.

#include "editor_bitmap.h"

extern "C" void __fastcall Game_FreeSlot(void** slot);

void EditorBitmap::Release(void) {
    if (this->pixels != 0) {
        Game_FreeSlot(reinterpret_cast<void **>(&this->pixels));
    }
    Graph_FreeBitmap(this);
}

// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x178250, 0x1782c6) (118 bytes)
// plus VC4.2 /GX EH handler and unwind thunks [0x1782c6, 0x1782fc) (54 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_178250; slot +0x00 of _g_anetServerItemVtable (.rdata:0x1b32c8).
// Semantic identity: ActiveNetServerListItem::`scalar deleting destructor'(unsigned int).

#include "ui_menu_widget.h"
#include "ui_bitmap.h"

struct ActiveNetServerListItem : UiMenuWidget {
    void *itemStyle;            // +0x28
    UiBitmap statusIconA;       // +0x2c..+0x5b
    UiBitmap statusIconB;       // +0x5c..+0x8b
    UiBitmap statusIconC;       // +0x8c..+0xbb

    ~ActiveNetServerListItem() {}
    void *ScalarDeletingDtor(unsigned int flags);
};

void *ActiveNetServerListItem::ScalarDeletingDtor(unsigned int flags)
{
    this->ActiveNetServerListItem::~ActiveNetServerListItem();
    if (flags & 1u) {
        ::operator delete(this);
    }
    return this;
}

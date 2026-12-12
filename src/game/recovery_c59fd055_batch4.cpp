// Clean-room reconstruction for lane DRAIN-c59fd055-batch4 (vc42-squad profile).
// Target image: GOG 2.1.0.46 DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
//
// Units:
// - 0x190290 (89 B):  @NetSlot_SetSlotInfo@8
// - 0x19e380 (100 B): _Zlib_InflateCodesNew (queue: provisional_sub_19e380)
// - 0x1a0220 (89 B):  ??0EditorString@@QAE@ABU0@@Z
// - 0x1affc0 (106 B): ?UpdateControls@TiWindow@@QAEXPAUUiControl@@@Z (queue: provisional_sub_1affc0)

#include <string.h>
#include "editor_string.h"
#include "retail_strings.h"

// ---------------------------------------------------------------------------
// 0x190290 (89 B): @NetSlot_SetSlotInfo@8
// Source: D:\Dev\Projects\DarkReign\ActivLink\Net_slot.c lines 264-265
// ---------------------------------------------------------------------------

struct NetSlotInfo {
    unsigned int words[4];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
extern char g_netSlotSourceFile[];       // RVA 0x2109f8 (bound)
extern char g_netSlotRangeCondition[];   // RVA 0x210a28 (bound)
extern char g_netSlotInfoCondition[];    // RVA 0x210a94 (proposed: "info")
extern NetSlotInfo g_netSlots[8];        // RVA 0x313e18 (bound)
}

extern "C" void __fastcall NetSlot_SetSlotInfo(int slot, const NetSlotInfo *info) {
    if (slot >= 8) {
        DR_ASSERT_FILE_AT(264, g_netSlotSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c",
                          g_netSlotRangeCondition, "slot < NET_MAX_PLAYERS");
    }
    if (info == 0) {
        DR_ASSERT_FILE_AT(265, g_netSlotSourceFile, "D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net_slot.c",
                          g_netSlotInfoCondition, "info");
    }
    g_netSlots[slot] = *info;
}

// ---------------------------------------------------------------------------
// 0x19e380 (100 B): _Zlib_InflateCodesNew
// zlib 1.0.4 infcodes.c inflate_codes_new
// ---------------------------------------------------------------------------

struct ZlibInflateHuft;

struct ZlibStream {
    unsigned char *nextIn;
    unsigned int availIn;
    unsigned long totalIn;
    unsigned char *nextOut;
    unsigned int availOut;
    unsigned long totalOut;
    const char *msg;
    void *state;
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size);
    void (__cdecl *zfree)(void *opaque, void *address);
    void *opaque;
};

struct ZlibInflateCodesState {
    int mode;                   // +0x00
    unsigned int len;           // +0x04
    unsigned int sub0;          // +0x08
    unsigned int sub1;          // +0x0c
    unsigned char lbits;        // +0x10
    unsigned char dbits;        // +0x11
    unsigned char pad12[2];     // +0x12
    ZlibInflateHuft *ltree;     // +0x14
    ZlibInflateHuft *dtree;     // +0x18
};

extern "C" ZlibInflateCodesState *__cdecl Zlib_InflateCodesNew(
    unsigned int bl,
    unsigned int bd,
    ZlibInflateHuft *tl,
    ZlibInflateHuft *td,
    ZlibStream *z) {
    ZlibInflateCodesState *c =
        (ZlibInflateCodesState *)z->zalloc(z->opaque, 1, sizeof(ZlibInflateCodesState));
    if (c != 0) {
        c->mode = 0;
        c->lbits = (unsigned char)bl;
        c->dbits = (unsigned char)bd;
        c->ltree = tl;
        c->dtree = td;
    }
    return c;
}

// ---------------------------------------------------------------------------
// 0x1a0220 (89 B): ??0EditorString@@QAE@ABU0@@Z
// ---------------------------------------------------------------------------

extern "C" void *__cdecl provisional_Me_cpp_routine_at_0xdcc90(unsigned int size); // RVA 0xdcc90 (claim)

EditorString::EditorString(const EditorString &other) {
    if (other.text != 0) {
        capacity = other.capacity;
        length = other.length;
        text = (char *)provisional_Me_cpp_routine_at_0xdcc90(capacity);
        memcpy(text, other.text, length + 1);
    } else {
        capacity = 0;
        length = 0;
        text = 0;
    }
}

// ---------------------------------------------------------------------------
// 0x1affc0 (106 B): ?UpdateControls@TiWindow@@QAEXPAUUiControl@@@Z
// Queue symbol: provisional_sub_1affc0
// ---------------------------------------------------------------------------

struct UiControl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Update();      // vtable +0x24

    UiControl *nextSibling;     // +0x04
    UiControl *firstChild;      // +0x08
    UiControl *parent;          // +0x0c
};

struct TiWindow {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void UpdateControlTree(UiControl *control); // vtable +0x20

    UiControl *rootControl;     // +0x04

    void UpdateControls(UiControl *control);
};

void TiWindow::UpdateControls(UiControl *control) {
    if (control != 0) {
        control->Update();
        UpdateControlTree(control->firstChild);
        return;
    }

    UiControl *cur = rootControl;
    while (cur != 0) {
        cur->Update();
        if (cur->firstChild != 0) {
            cur = cur->firstChild;
        } else if (cur->nextSibling != 0) {
            cur = cur->nextSibling;
        } else {
            do {
                cur = cur->parent;
                if (cur == 0) {
                    break;
                }
            } while (cur->nextSibling == 0);
            if (cur != 0) {
                cur = cur->nextSibling;
            }
        }
    }
}

#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1b0a90, 157 retail bytes.
// Retained provenance: provisional_sub_1b0a90 (Interface/IDesktop.cpp).
// IDesktop::RemoveObject(UiObject *o, int suppressCallback) -- asserts o != 0,
// copies o's UiBounds subobject (+0x10) with width/height incremented by 1,
// invokes virtual detach (vtable +0x80) and invalidate (vtable +0x78),
// optionally triggers the embedded callback at +0xb4/+0x144, and sets bit 1
// in flags (+0x140).

extern "C" {
extern const void *rectMethods[];                 // RVA 0x1b2780 (_menuBoundsTable)
extern const char retail_source_path_00213198[];      // RVA 0x213198
extern const char provisional_IDesktop_condition_o[]; // RVA 0x213194
void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

struct UiBounds {
    const void **vtable; // +0x00
    int x;               // +0x04
    int y;               // +0x08
    int width;           // +0x0c
    int height;          // +0x10

    UiBounds() : vtable(rectMethods) {}
};

struct UiBase {
    unsigned char reserved[0x10];
};

struct UiObject : UiBase, UiBounds {
};

struct IDesktopCallbackTarget {
    unsigned char state[0x8c]; // +0xb4 .. +0x13f
};

typedef void (IDesktopCallbackTarget::*IDesktopCallbackFn)();

struct IDesktop {
    virtual void vslot00();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void InvalidateRect(UiBounds *bounds); // vtable +0x78 (slot 30)
    virtual void vslot31();
    virtual void DetachObject(UiObject *o);        // vtable +0x80 (slot 32)

    unsigned char unknown04[0xb0];                 // +0x04 .. +0xb3
    IDesktopCallbackTarget callbackTarget;         // +0xb4 .. +0x13f
    unsigned int flags;                            // +0x140
    IDesktopCallbackFn onChangeCallback;           // +0x144

    void RemoveObject(UiObject *o, int suppressCallback);
};

void IDesktop::RemoveObject(UiObject *o, int suppressCallback) {
    UiBounds dirtyRect;

    if (!o) {
        DR_ASSERT_FILE_AT(
            527,
            retail_source_path_00213198,
            "D:\\Dev\\Projects\\DarkReign\\Interface\\IDesktop.cpp",
            provisional_IDesktop_condition_o,
            "o"
        );
    }

    UiBounds *bounds = o;
    dirtyRect.x = bounds->x;
    dirtyRect.y = bounds->y;
    dirtyRect.width = bounds->width;
    dirtyRect.height = bounds->height;
    dirtyRect.width++;
    dirtyRect.height++;

    DetachObject(o);
    InvalidateRect(&dirtyRect);

    if (!suppressCallback && onChangeCallback != 0) {
        (callbackTarget.*onChangeCallback)();
    }

    flags |= 2;
}

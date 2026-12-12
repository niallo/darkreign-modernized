// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// RVA 0x1b0fc0, size 31 B (queue symbol: provisional_sub_1b0fc0)
// Initializes a 20-byte menu bounds / rect object with _menuBoundsTable vtable and zeroed fields.

extern "C" {
extern void *rectMethods;
}

struct MenuBoundsObj {
    void *vtable;   // +0x00
    int field04;    // +0x04
    int field08;    // +0x08
    int field0c;    // +0x0c
    int field10;    // +0x10
};

MenuBoundsObj *__stdcall UiMenuBounds_Init(MenuBoundsObj *obj, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    obj->vtable = &rectMethods;
    obj->field04 = 0;
    obj->field08 = 0;
    obj->field0c = 0;
    obj->field10 = 0;
    return obj;
}

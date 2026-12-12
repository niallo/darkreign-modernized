#ifndef DARKREIGN_MM_SCREEN_MANAGER_H
#define DARKREIGN_MM_SCREEN_MANAGER_H

// Shared MultiMenu screen manager layout evidenced by GOG 2.1.0.46 DKREIGN.EXE
// callers including _MultiMenuChat_HandleKicked (0x1496c0) and
// _MultiMenuChat_HandleSessionLost (0x149730):
// - Do not type manager slot +0x40 from scenario-label calls: at RVAs
//   0x142075/0x1420a2 the receivers come from label storage 0x30f574/0x30f578,
//   not manager storage 0x30f44c. Each passes the formatted text pointer.
//   Evidence: docs/drive/multimenuchat-ca29be4e/audit.json.
// - vtable slot +0x64: FocusControl(void *, int), evidenced at
//   RVA 0x13d460 (push 1; push control; ECX=manager; call [vtable+0x64]).
// - vtable slot +0x78: callers pass one pointer to a bounds subobject.
//   At RVAs 0x147dcd and 0x1488f0, ECX comes from the existing manager
//   storage RVA 0x30f44c; the stack argument is control ? control+0x10 : 0.
//   This is not the directory-item bounds base at +0x0c. Return value and
//   concrete bounds class are not established here; vfn78 remains untyped.
//   Evidence: docs/drive/multimenuchat-a3d5d218/audit.json.
// - vtable slot +0x90 (index 36): setFocus(void *control)
// - field +0x144: onUpdate callback pointer
struct MmScreenManager {
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual void vfn1c();
    virtual void vfn20();
    virtual void vfn24();
    virtual void vfn28();
    virtual void vfn2c();
    virtual void vfn30();
    virtual void vfn34();
    virtual void vfn38();
    virtual void vfn3c();
    virtual void vfn40();
    virtual void vfn44();
    virtual void vfn48();
    virtual void vfn4c();
    virtual void vfn50();
    virtual void vfn54();
    virtual void vfn58();
    virtual void vfn5c();
    virtual void vfn60();
    virtual void FocusControl(void *, int); // +0x64; control receiver, focus flag
    virtual void vfn68();
    virtual void vfn6c();
    virtual void vfn70();
    virtual void vfn74();
    virtual void vfn78();
    virtual void vfn7c();
    virtual void vfn80();
    virtual void vfn84();
    virtual void vfn88();
    virtual void vfn8c();
    virtual void setFocus(void *control); // +0x90

    unsigned char pad04[0x140];
    void *onUpdate; // +0x144
};

#endif

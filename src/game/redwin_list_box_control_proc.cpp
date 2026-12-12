#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18a8c0, 0x18a9b7) (247 bytes).
// Queue symbol: @Redwin_ListBoxControlProc@24.
// Built-in RedWin list-box control window procedure.
// Handles list-box specific messages (0x28, 0x2c, 0x62, 0x6b) and delegates
// unhandled messages to Redwin_ScrollBoxControlProc; handled cases fall through
// to Redwin_DefaultControlProc.
#include "redwin_control.h"

struct RedwinControlNode {
#ifdef DR_PORT_LP64
    RedwinControlNode *nextSibling;           // +0x00
    RedwinControlNode *parent;                // +0x08
    unsigned char unknownBody[0x90 - 0x10];   // +0x10 .. +0x8f
    RedwinControlProc handler;                // +0x90 (144)
#else
    unsigned char unknownPrefix[0x04];        // +0x00 .. +0x03
    RedwinControlNode *parent;                // +0x04
    unsigned char unknownBody[0x5c];          // +0x08 .. +0x63
    RedwinControlProc handler;                // +0x64 (100)
#endif
};

DR_I386_SIZE_CHECK(DrRedwinControlNodeSizeCheck, sizeof(RedwinControlNode) == 0x68);

struct RedwinListBoxControl {
    RedwinControlNode node;                   // +0x00 .. +0x67
    RedwinControlNode *scrollControl;         // +0x68 ('SCRL' child)
    RedwinControlNode *listControl;           // +0x6c ('LIST' child)
};

DR_I386_SIZE_CHECK(DrRedwinListBoxControlSizeCheck, sizeof(RedwinListBoxControl) == 0x70);

extern "C" {

typedef void (__fastcall *RedwinEnumFileCallback)(
    const char *fileName,
    unsigned int flags,
    unsigned long isDirectory,
    void *userData);

extern RedwinListBoxControl *g_redwinEnumListBoxControl; // RVA 0x312f74 (_g_redwinEnumListBoxControl)

void __fastcall Redwin_ListBoxEnumFileCallback(
    const char *fileName,
    unsigned int flags,
    unsigned long isDirectory,
    void *userData); // RVA 0x18a620 (@Redwin_ListBoxEnumFileCallback@16)

void __fastcall Redwin_EnumerateFiles(
    RedwinEnumFileCallback callback,
    const char *pattern,
    unsigned int flags,
    void *userData); // RVA 0x18c390 (@Redwin_EnumerateFiles@16)

int __fastcall Redwin_ScrollBoxControlProc(
    void *control,
    unsigned long message,
    unsigned long param1,
    unsigned long param2,
    unsigned long param3,
    unsigned long param4); // RVA 0x18a6a0 (@Redwin_ScrollBoxControlProc@24)

int __fastcall Redwin_DefaultControlProc(
    void *control,
    unsigned long message,
    unsigned long param1,
    unsigned long param2,
    unsigned long param3,
    unsigned long param4); // RVA 0x189030 (@Redwin_DefaultControlProc@24)

static inline void Redwin_DispatchControlMessage(
    RedwinControlNode *target,
    unsigned long message,
    unsigned long param1,
    unsigned long param2,
    unsigned long param3,
    unsigned long param4) {
    if (target != 0 && target->handler != 0) {
        target->handler(target, message, param1, param2, param3, param4);
    }
}

int __fastcall Redwin_ListBoxControlProc(
    void *controlInstance,
    unsigned long message,
    unsigned long param1,
    unsigned long param2,
    unsigned long param3,
    unsigned long param4) {
    RedwinListBoxControl *control = (RedwinListBoxControl *)controlInstance;

    switch (message & 0xffff) {
    case 0x28:
        Redwin_DispatchControlMessage(
            control->listControl, 0x68, param1, param2, 0, 0);
        break;
    case 0x2c:
        Redwin_DispatchControlMessage(
            control->node.parent, 0x2c, param1, param2, param3, param4);
        break;
    case 0x62:
        g_redwinEnumListBoxControl = control;
        Redwin_EnumerateFiles(
            Redwin_ListBoxEnumFileCallback,
            (const char *)param1,
            (unsigned int)param2,
            (void *)param3);
        break;
    case 0x6b:
        Redwin_DispatchControlMessage(
            control->node.parent, message, param1, param2, param3, param4);
        break;
    default:
        return Redwin_ScrollBoxControlProc(
            control, message, param1, param2, param3, param4);
    }

    return Redwin_DefaultControlProc(
        control, message, param1, param2, param3, param4);
}

} // extern "C"

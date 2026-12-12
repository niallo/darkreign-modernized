// LP64 override for src/recovery_18a620.cpp (RVA 0x18a620).
// Uses canonical LP64 RedwinControlBase (handler at +0x90 instead of i386 +0x64).

#include "redwin.h"

typedef int (__fastcall *RedwinFileFilterFn)(const char *fileName);

extern "C" {
RedwinControlBase *g_redwinEnumListBoxControl = {};
}

extern "C" void __fastcall Redwin_ListBoxEnumFileCallback(
    const char *fileName,
    unsigned int flags,
    int isDirectory,
    RedwinFileFilterFn filterCallback) {
    if (isDirectory) {
        if ((flags & 4u) == 0) {
            return;
        }
    } else {
        if ((flags & 2u) == 0) {
            return;
        }
    }

    if (fileName[0] == '.' && fileName[1] == '\0') {
        return;
    }
    if (fileName[0] == '.' && fileName[1] == '.' && fileName[2] == '\0') {
        if ((flags & 1u) == 0) {
            return;
        }
    }

    if (filterCallback && !filterCallback(fileName)) {
        return;
    }

    RedwinControlBase *control = g_redwinEnumListBoxControl;
    if (control && control->handler) {
        control->handler(control, 0x63, (unsigned long)(dr_uptr)fileName, 0, 0, 0);
    }
}

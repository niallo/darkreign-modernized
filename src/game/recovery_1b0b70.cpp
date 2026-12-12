// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b0b70, 0x1b0bc8) (88 bytes)
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue provenance: provisional_sub_1b0b70
// Semantic name: TiWindow::FindControlByName (?FindControlByName@TiWindow@@QAEPAUUiControl@@PBD@Z)
// Compiler profile: vc42-squad

extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char *lhs, const char *rhs);

struct UiControl {
    unsigned char vtableSlot[0x04]; // +0x00
    UiControl *nextSibling;         // +0x04
    UiControl *firstChild;          // +0x08
    UiControl *parent;              // +0x0c
    unsigned char reserved10[0x1c]; // +0x10..+0x2b
    const char *name;               // +0x2c
};

struct TiWindow {
    unsigned char header00[0x04];   // +0x00..+0x03
    UiControl *rootControl;         // +0x04

    UiControl *FindControlByName(const char *name);
};

UiControl *TiWindow::FindControlByName(const char *name) {
    UiControl *cursor = rootControl;
    while (cursor != 0 && _strcmpi(cursor->name, name) != 0) {
        if (cursor->firstChild != 0) {
            cursor = cursor->firstChild;
        } else {
            while (cursor->nextSibling == 0) {
                cursor = cursor->parent;
                if (cursor == 0) {
                    break;
                }
            }
            if (cursor != 0) {
                cursor = cursor->nextSibling;
            } else {
                cursor = 0;
            }
        }
    }
    return cursor;
}

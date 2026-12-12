// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b0280, 0x1b02ee) (110 bytes)
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Queue provenance: provisional_sub_1b0280
// Semantic name: TiWindow::SetCaptureControl (?SetCaptureControl@TiWindow@@QAEXPAUUiControl@@@Z)
// Compiler profile: vc42-squad

struct UiControl {
    const void **vtable;            // +0x00
    UiControl *nextSibling;         // +0x04
    UiControl *firstChild;          // +0x08
    UiControl *parent;              // +0x0c
};

struct TiWindow {
    unsigned char header[0x14];     // +0x00..+0x13
    UiControl *capturePath[10];     // +0x14..+0x3b
    int capturePathCount;           // +0x3c
    unsigned char reserved40[0x40]; // +0x40..+0x7f
    UiControl **capturePathPtr;     // +0x80
    UiControl *captureTopControl;   // +0x84
    UiControl *captureControl;      // +0x88

    void SetCaptureControl(UiControl *control);
};

void TiWindow::SetCaptureControl(UiControl *control) {
    captureControl = control;
    if (control != 0) {
        capturePathCount = 0;
        capturePath[capturePathCount++] = 0;
        while (control != 0) {
            capturePath[capturePathCount++] = control;
            control = control->parent;
        }
        captureTopControl = capturePath[capturePathCount - 1];
        capturePathPtr = &capturePath[capturePathCount - 2];
    } else {
        captureTopControl = 0;
        capturePathPtr = 0;
    }
}

#ifndef DR_UI_BUTTON_BASE_H
#define DR_UI_BUTTON_BASE_H

// Shared UI button base subobject (0x138 bytes) whose destructor lives at
// GOG 2.1.0.46 DKREIGN.EXE RVA 0x14e110 (??1UiButtonBase@@QAE@XZ).
// Used by UiHoldButton, UiCheckBox, and related button controls.
struct UiButtonBase {
    unsigned char buttonBaseData[0x138]; // +0x00..+0x137

    ~UiButtonBase(); // RVA 0x14e110 (??1UiButtonBase@@QAE@XZ)
};

#endif // DR_UI_BUTTON_BASE_H

// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x1b05a0, 0x1b0a6c) (1228 bytes)
// Provisional queue symbol: provisional_sub_1b05a0
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Semantic summary:
// UiManager::RunEventLoop(int unusedParam, int skipIdleCallback)
// Main UI event dispatch loop. Sets the active-loop flag (bit 1) in `flags`
// and loops while both running (bit 0) and active-loop (bit 1) remain set.
// Each iteration polls input, updates mouse/keyboard state, dispatches mouse
// move/hover/button events, handles keyboard focus/Tab-cycling/unhandled-key
// callbacks, fires left/right mouse button hold/repeat events, invokes the
// optional idle callback, and renders the frame. Returns `exitCode`.

struct UiPoint {
    void *vtable;               // +0x00
    int x;                      // +0x04
    int y;                      // +0x08
};

struct UiMouseState {
    void *vtable;               // +0x00 (at UiManager +0xb4)
    int x;                      // +0x04 (+0xb8)
    int y;                      // +0x08 (+0xbc)
    int z;                      // +0x0c (+0xc0)
    unsigned int buttons;       // +0x10 (+0xc4)
    unsigned int modifiers;     // +0x14 (+0xc8)
};

struct UiKeyEvent {
    void *vtable;               // +0x00 (at UiManager +0xa8)
    int code;                   // +0x04 (+0xac)
    int extra;                  // +0x08 (+0xb0)
};

struct UiEventHandler {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void OnMouseEvent(int controlId, int eventType, UiMouseState *mouseState); // +0x14
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void OnKeyEvent(int controlId, UiKeyEvent *keyEvent); // +0x30
};

struct UiControl {
    void *vtable;               // +0x00
    UiControl *nextSibling;     // +0x04
    UiControl *firstChild;      // +0x08
    UiControl *parent;          // +0x0c
    void *boundsVtable;         // +0x10
    int x;                      // +0x14
    int y;                      // +0x18
    int width;                  // +0x1c
    int height;                 // +0x20
    unsigned int controlFlags;  // +0x24
};

typedef void (__fastcall *UiIdleCallback)(UiMouseState *mouseState);
typedef void (__fastcall *UiUnhandledKeyCallback)(UiKeyEvent *keyEvent, UiMouseState *mouseState);

struct UiManager {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual unsigned int GetTime();                             // +0x10
    virtual void SetActiveControl(UiControl *control);          // +0x14
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void PollInput();                                   // +0x4c
    virtual void UpdateMouse();                                 // +0x50
    virtual void UpdateKeyboard();                              // +0x54
    virtual void RenderFrame();                                 // +0x58
    virtual void Slot5c();
    virtual void Slot60();
    virtual void SetFocusControl(UiControl *control, int notify); // +0x64

    UiControl *rootControl;             // +0x04
    unsigned int reserved08;            // +0x08
    unsigned int repeatInitialDelay;    // +0x0c
    unsigned int repeatInterval;        // +0x10
    unsigned char pad14[0x6c];          // +0x14..+0x7f
    int activeControlId;                // +0x80
    UiEventHandler *activeEventHandler; // +0x84
    UiControl *activeControl;           // +0x88
    UiControl *hoverControl;            // +0x8c
    int focusControlId;                 // +0x90
    UiControl *focusControl;            // +0x94
    UiEventHandler *focusEventHandler;  // +0x98
    unsigned char pad9c[0x0c];          // +0x9c..+0xa7
    UiKeyEvent keyEvent;                // +0xa8..+0xb3
    UiMouseState mouseState;            // +0xb4..+0xcb
    unsigned char padcc[0x10];          // +0xcc..+0xdb
    UiMouseState prevMouseState;        // +0xdc..+0xf3
    unsigned char padf4[0x38];          // +0xf4..+0x12b
    int mouseEventType;                 // +0x12c
    int keyEventType;                   // +0x130
    unsigned int reserved134;           // +0x134
    int exitCode;                       // +0x138
    unsigned int repeatTimer;           // +0x13c
    unsigned int flags;                 // +0x140
    UiIdleCallback idleCallback;        // +0x144
    UiUnhandledKeyCallback unhandledKeyCallback; // +0x148

    UiControl *FindControlAtPoint(UiPoint *point, UiControl *control);
    int RunEventLoop(int unusedParam, int skipIdleCallback);
};

int UiManager::RunEventLoop(int unusedParam, int skipIdleCallback) {
    (void)unusedParam;

    flags |= 0x2;
    while ((flags & 0x1) && (flags & 0x2)) {
        mouseEventType = 0;
        keyEventType = 0;
        PollInput();
        UpdateMouse();
        UpdateKeyboard();

        if (mouseEventType == 9 || (flags & 0x20)) {
            flags &= ~0x20;
            prevMouseState.x = mouseState.x;
            prevMouseState.y = mouseState.y;
            prevMouseState.z = mouseState.z;
            prevMouseState.buttons = mouseState.buttons;
            prevMouseState.modifiers = mouseState.modifiers;

            if (!(flags & 0x4)) {
                hoverControl = FindControlAtPoint((UiPoint *)&mouseState, rootControl);
            }

            if (activeControl != 0) {
                if (hoverControl != activeControl) {
                    if ((activeControl->controlFlags & 0x100) && (mouseState.buttons & 0x3)) {
                        if (activeControl->controlFlags & 0x20) {
                            activeEventHandler->OnMouseEvent(activeControlId, mouseEventType, &mouseState);
                        }
                    } else {
                        activeEventHandler->OnMouseEvent(activeControlId, 2, &mouseState);
                        SetActiveControl(hoverControl);
                        if (activeControl != 0) {
                            activeEventHandler->OnMouseEvent(activeControlId, 1, &mouseState);
                        }
                    }
                } else if (activeControl->controlFlags & 0x20) {
                    activeEventHandler->OnMouseEvent(activeControlId, mouseEventType, &mouseState);
                }
            } else if (hoverControl != 0) {
                SetActiveControl(hoverControl);
                activeEventHandler->OnMouseEvent(activeControlId, 1, &mouseState);
            }
        } else if (mouseEventType != 0) {
            if ((mouseEventType == 3 || mouseEventType == 7) && focusControl != 0) {
                SetFocusControl(0, 1);
            }

            if (activeControl != 0) {
                switch (mouseEventType) {
                case 3:
                    if (activeControl != 0 && (activeControl->controlFlags & 0x2)) {
                        repeatTimer = GetTime() + repeatInitialDelay;
                    }
                    activeEventHandler->OnMouseEvent(activeControlId, mouseEventType, &mouseState);
                    break;
                case 4:
                case 8:
                    if (hoverControl != activeControl && !(mouseState.buttons & 0x3)) {
                        if (activeControl != 0) {
                            activeEventHandler->OnMouseEvent(activeControlId, 2, &mouseState);
                        }
                        SetActiveControl(hoverControl);
                        if (activeControl != 0) {
                            activeEventHandler->OnMouseEvent(activeControlId, 1, &mouseState);
                        }
                    } else if (activeControl != 0) {
                        activeEventHandler->OnMouseEvent(activeControlId, mouseEventType, &mouseState);
                    }
                    break;
                case 7:
                    if (activeControl != 0 && (activeControl->controlFlags & 0x4)) {
                        repeatTimer = GetTime() + repeatInitialDelay;
                    }
                    activeEventHandler->OnMouseEvent(activeControlId, mouseEventType, &mouseState);
                    break;
                default:
                    activeEventHandler->OnMouseEvent(activeControlId, mouseEventType, &mouseState);
                    break;
                }
            }
        }

        if (focusControl != 0) {
            if (keyEventType != 0xd) {
                focusEventHandler->OnMouseEvent(focusControlId, 0xe, &mouseState);
            } else {
                if (keyEvent.code == 0xf && focusControl != 0) {
                    UiControl *next = focusControl;
                    do {
                        next = next->nextSibling;
                        if (next == 0) {
                            next = focusControl->parent->firstChild;
                        }
                    } while (next != focusControl && !(next->controlFlags & 0x8000));

                    if (next != focusControl) {
                        focusEventHandler->OnKeyEvent(focusControlId, &keyEvent);
                        SetFocusControl(next, 1);
                    }
                }
                focusEventHandler->OnKeyEvent(focusControlId, &keyEvent);
            }
        } else {
            if (keyEventType == 0xd && unhandledKeyCallback != 0) {
                unhandledKeyCallback(&keyEvent, &mouseState);
            }
            keyEventType = 0;
        }

        if (activeControl != 0) {
            if (mouseState.buttons & 0x1) {
                if (activeControl->controlFlags & 0x8) {
                    activeEventHandler->OnMouseEvent(activeControlId, 3, &mouseState);
                } else if ((activeControl->controlFlags & 0x2) && GetTime() > repeatTimer) {
                    repeatTimer = GetTime() + repeatInterval;
                    activeEventHandler->OnMouseEvent(activeControlId, 3, &mouseState);
                }
            }
            if (mouseState.buttons & 0x2) {
                if (activeControl->controlFlags & 0x10) {
                    activeEventHandler->OnMouseEvent(activeControlId, 7, &mouseState);
                } else if ((activeControl->controlFlags & 0x4) && GetTime() > repeatTimer) {
                    repeatTimer = GetTime() + repeatInterval;
                    activeEventHandler->OnMouseEvent(activeControlId, 7, &mouseState);
                }
            }
        }

        if (idleCallback != 0 && skipIdleCallback == 0) {
            idleCallback(&mouseState);
        }

        RenderFrame();
    }

    return exitCode;
}

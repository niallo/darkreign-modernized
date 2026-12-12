#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x18aff0, 0x18b3c4) (980 bytes).
// Original unit: D:\Dev\Projects\DarkReign\Shell\redwin.c (adjacent to RedWin_CreateControl
// at 0x18ae70 and Redwin_DrainPendingEvents at 0x18b3d0).
// Queue provenance: provisional_sub_18aff0.
// Semantic name: Redwin_RunModalLoop (runs the modal event/paint loop for a root RedWin control
// until rootControl->modalResult becomes non-zero, returning that result code).

#include <stdint.h>
#include "redwin_control.h"

struct RedwinControlInstance {
    RedwinControlInstance *nextSibling;   // +0x00
    RedwinControlInstance *parent;        // +0x08
    RedwinControlInstance *firstChild;    // +0x10
#ifdef DR_PORT_LP64
    uint32_t classTag;                    // +0x18
    uint32_t reserved10;                  // +0x1c
    int style;                            // +0x20 (bit 0 = non-interactive / hit-test disabled)
    uint32_t reserved18;                  // +0x24
    void *stateFlags;                     // +0x28 (RedwinControlBase::userData)
    dr_uptr focusFlags;             // +0x30 (RedwinControlBase::fontHandle)
    short outlineColor;                   // +0x38
    short reserved26;                     // +0x3a
    short highlightColor;                 // +0x3c
    short reserved2a;                     // +0x3e
    short shadowColor;                    // +0x40
    unsigned char reserved2e[0x26];       // +0x42 .. +0x67
    int drawX;                            // +0x68
    int drawY;                            // +0x6c
    int drawWidth;                        // +0x70
    int drawHeight;                       // +0x74
    int clipX;                            // +0x78
    int clipY;                            // +0x7c
    int clipWidth;                        // +0x80
    int clipHeight;                       // +0x84
    int modalResult;                      // +0x88 (non-zero exits Redwin_RunModalLoop)
    int modalResultPad;                   // +0x8c
    RedwinControlProc handler;            // +0x90
#else
    dr_uptr classTag;               // +0x0c
    dr_uptr reserved10;             // +0x10
    int style;                            // +0x14 (bit 0 = non-interactive / hit-test disabled)
    dr_uptr reserved18;             // +0x18
    unsigned long stateFlags;             // +0x1c
    dr_uptr focusFlags;             // +0x20
    short outlineColor;                   // +0x24
    short reserved26;                     // +0x26
    short highlightColor;                 // +0x28
    short reserved2a;                     // +0x2a
    short shadowColor;                    // +0x2c
    unsigned char reserved2e[0x12];       // +0x2e .. +0x3f
    int drawX;                            // +0x40
    int drawY;                            // +0x44
    int drawWidth;                        // +0x48
    int drawHeight;                       // +0x4c
    int clipX;                            // +0x50
    int clipY;                            // +0x54
    int clipWidth;                        // +0x58
    int clipHeight;                       // +0x5c
    int modalResult;                      // +0x60 (non-zero exits Redwin_RunModalLoop)
    RedwinControlProc handler;            // +0x64
#endif
};

DR_I386_SIZE_CHECK(DrRedwinControlInstanceSizeCheck, sizeof(RedwinControlInstance) == 0x68);

#include <stdint.h>
static_assert(offsetof(RedwinControlInstance, modalResult) == 0x88);
static_assert(offsetof(RedwinControlInstance, handler) == 0x90);

struct RedwinPendingEvent {
    uint32_t flags;                       // +0x00 (0x80 = key press)
    int32_t x;                            // +0x04
    int32_t y;                            // +0x08
    uint32_t mouseWord;                   // +0x0c
    uint8_t ascii;                        // +0x10
    int32_t scanCode;                     // +0x14
    uint32_t modifiers;                   // +0x18
    uint32_t mouseButtonEvent;            // +0x1c
    RedwinPendingEvent *next;             // +0x20
};

DR_I386_SIZE_CHECK(DrRedwinPendingEventSizeCheck, sizeof(RedwinPendingEvent) == 36);

enum {
    REDWIN_MSG_LBUTTONDOWN = 0x00000028UL,
    REDWIN_MSG_LBUTTONUP   = 0x00000029UL,
    REDWIN_MSG_RBUTTONDOWN = 0x0000002aUL,
    REDWIN_MSG_RBUTTONUP   = 0x0000002bUL,
    REDWIN_MSG_KEYPRESS    = 0x0000002cUL,
    REDWIN_MSG_IDLE        = 0x80000003UL,
    REDWIN_MSG_PAINT       = 0x80000010UL,
    REDWIN_MSG_MOUSEMOVE   = 0x80000020UL
};

extern "C" {

// RVA 0x64230 (semantic alias for existing claim @provisional_sub_64230@8)
void __fastcall Event_CollectPending(RedwinPendingEvent **tail, RedwinPendingEvent **head);

// RVA 0x64520 (@Event_Dequeue@12)
int __fastcall Event_Dequeue(RedwinPendingEvent **tail,
                             RedwinPendingEvent **head,
                             RedwinPendingEvent *event);

// RVA 0x860d0 (@Mouse_SamplePollPoint@12)
void __fastcall Mouse_SamplePollPoint(int *x, int *y, int *buttons);

// RVA 0x9cd80 (@BackBuffer_Present@0)
void __fastcall BackBuffer_Present();

// RVA 0x188750 (@Redwin_StepPaletteFade@0)
void __fastcall Redwin_StepPaletteFade();

extern int dr_platform_should_quit(void);

// RVA 0x188f80 (@Redwin_SendMessage@24)
int __fastcall Redwin_SendMessage(void *control,
                                  dr_uptr message,
                                  dr_uptr param1,
                                  dr_uptr param2,
                                  dr_uptr param3,
                                  dr_uptr param4);

// RVA 0x188fc0 (unbound; recursive point hit-test over RedWin control tree)
RedwinControlInstance *__fastcall Redwin_HitTestControl(RedwinControlInstance *control,
                                                        int x,
                                                        int y);

// RVA 0x20f074 (unbound .data DWORD; incremented on each dispatched key event)
extern unsigned long g_redwinKeySequence;

static __inline RedwinControlInstance *Redwin_HitTestControlInline(RedwinControlInstance *control,
                                                                   int x,
                                                                   int y) {
    RedwinControlInstance *curr = control;
    while (curr != 0) {
        if (curr->drawX <= x &&
            curr->drawY <= y &&
            curr->drawX + curr->drawWidth > x &&
            curr->drawY + curr->drawHeight > y) {
            if (curr->firstChild != 0) {
                RedwinControlInstance *child = Redwin_HitTestControl(curr->firstChild, x, y);
                if (child != 0) {
                    return child;
                }
            }
            return (curr->style & 1) ? 0 : curr;
        }
        curr = curr->nextSibling;
    }
    return 0;
}

static __inline void Redwin_SendMessageInline(RedwinControlInstance *control,
                                              dr_uptr message,
                                              dr_uptr param1,
                                              dr_uptr param2,
                                              dr_uptr param3,
                                              dr_uptr param4) {
    if (control != 0 && control->handler != 0) {
        control->handler(control, message, param1, param2, param3, param4);
    }
}

int __fastcall Redwin_RunModalLoop(RedwinControlInstance *rootControl) {
    int mouseY = 0;
    int mouseX = 0;
    int mouseButtons = 0;
    int lastMouseX = -1;
    int lastMouseY = -1;
    int lastMouseButtons = 0;
    RedwinPendingEvent *eventTail = 0;
    RedwinPendingEvent *eventHead = 0;
    RedwinPendingEvent event;

    if (rootControl == 0) {
        return 0;
    }

    Redwin_SendMessage(rootControl, REDWIN_MSG_PAINT, 0, 0, 0, 0);
    BackBuffer_Present();
    Redwin_StepPaletteFade();

    do {
        Mouse_SamplePollPoint(&mouseX, &mouseY, &mouseButtons);

        if (lastMouseX != mouseX || lastMouseY != mouseY) {
            Redwin_SendMessage(rootControl,
                               REDWIN_MSG_MOUSEMOVE,
                               (unsigned long)mouseX,
                               (unsigned long)mouseY,
                               (unsigned long)mouseButtons,
                               0);
        }

        if (mouseButtons != lastMouseButtons) {
            if ((mouseButtons & 1) != 0 && (lastMouseButtons & 1) == 0) {
                RedwinControlInstance *target =
                    Redwin_HitTestControl(rootControl, mouseX, mouseY);
                Redwin_SendMessage(target,
                                   REDWIN_MSG_LBUTTONDOWN,
                                   (unsigned long)mouseX,
                                   (unsigned long)mouseY,
                                   (unsigned long)mouseButtons,
                                   0);
            }
            if ((mouseButtons & 1) == 0 && (lastMouseButtons & 1) != 0) {
                RedwinControlInstance *target =
                    Redwin_HitTestControlInline(rootControl, mouseX, mouseY);
                Redwin_SendMessageInline(target,
                                         REDWIN_MSG_LBUTTONUP,
                                         (unsigned long)mouseX,
                                         (unsigned long)mouseY,
                                         (unsigned long)mouseButtons,
                                         0);
            }
            if ((mouseButtons & 2) != 0 && (lastMouseButtons & 2) == 0) {
                RedwinControlInstance *target =
                    Redwin_HitTestControlInline(rootControl, mouseX, mouseY);
                Redwin_SendMessageInline(target,
                                         REDWIN_MSG_RBUTTONDOWN,
                                         (unsigned long)mouseX,
                                         (unsigned long)mouseY,
                                         (unsigned long)mouseButtons,
                                         0);
            }
            if ((mouseButtons & 2) == 0 && (lastMouseButtons & 2) != 0) {
                RedwinControlInstance *target =
                    Redwin_HitTestControlInline(rootControl, mouseX, mouseY);
                Redwin_SendMessageInline(target,
                                         REDWIN_MSG_RBUTTONUP,
                                         (unsigned long)mouseX,
                                         (unsigned long)mouseY,
                                         (unsigned long)mouseButtons,
                                         0);
            }
        }

        eventTail = 0;
        eventHead = 0;
        Event_CollectPending(&eventTail, &eventHead);
        while (Event_Dequeue(&eventTail, &eventHead, &event) != 0) {
            if (event.flags == 0x80U) {
                unsigned long keySequence = g_redwinKeySequence++;
                RedwinControlInstance *target =
                    Redwin_HitTestControlInline(rootControl, event.x, event.y);
                Redwin_SendMessageInline(target,
                                         REDWIN_MSG_KEYPRESS,
                                         (unsigned long)event.ascii,
                                         (unsigned long)event.scanCode,
                                         event.modifiers,
                                         keySequence);
            }
        }

        lastMouseX = mouseX;
        lastMouseY = mouseY;
        lastMouseButtons = mouseButtons;

        Redwin_SendMessageInline(rootControl,
                                 REDWIN_MSG_IDLE,
                                 (unsigned long)lastMouseX,
                                 (unsigned long)lastMouseY,
                                 (unsigned long)lastMouseButtons,
                                 0);
        Redwin_SendMessageInline(rootControl, REDWIN_MSG_PAINT, 0, 0, 0, 0);
        BackBuffer_Present();
        Redwin_StepPaletteFade();
        if (dr_platform_should_quit()) {
            rootControl->modalResult = 0xff;
        }
    } while (rootControl->modalResult == 0);

    return rootControl->modalResult;
}

}

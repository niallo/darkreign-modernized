// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE span [0x1addb0, 0x1adf5c) (428 bytes).
// Queue symbol: provisional_sub_1addb0 (profile: vc42-squad).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Semantic identity: UiPopupWindow::HandleKeyDown(UiControl **, const UiKeyEvent *)
//
// Retail evidence:
// - Placed in g_uiPopupWindowVtable (RVA 0x1b38f0) at virtual slot +0x30.
// - If *controlStack is non-null, forwards the key event to (*controlStack)->HandleKeyDown
//   (slot +0x30) with controlStack - 1.
// - Switches on event->scanCode (+0x04) for popup shortcut keys:
//   * 0x01 (ESC): triggers Cancel (+0xa8, result g_popupCancelResult @ 0x2130e4 = 24)
//     or falls back to No (+0xb0, result g_popupNoResult @ 0x2130ec = 28).
//   * 0x15 ('Y'): triggers Yes (+0xac, result g_popupYesResult @ 0x2130e8 = 27).
//   * 0x1c (Enter): triggers Ok (+0xa4, result g_popupOkResult @ 0x2130e0 = 23)
//     or falls back to Yes (+0xac, result g_popupYesResult @ 0x2130e8 = 27).
//   * 0x1e ('A'): triggers Abort (+0xb4, result g_popupAbortResult @ 0x2130f0 = 29).
//   * 0x31 ('N'): triggers No (+0xb0, result g_popupNoResult @ 0x2130ec = 28).
// - Each matched button clears modal flag bit 0x2 in g_uiManager->modalFlags (+0x140)
//   and stores the corresponding result code in g_uiManager->modalResult (+0x138).

struct UiKeyEvent {
    int type;       // +0x00

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_4_0[4];
#endif
    int scanCode;   // +0x04
};

class UiControl {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void HandleKeyDown(UiControl **controlStack, const UiKeyEvent *event); // +0x30
};

struct UiManager {
    unsigned char pad00[0x138];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_312_0[60];
#endif
    int modalResult;            // +0x138
    int pad13c;                 // +0x13c
    unsigned int modalFlags;    // +0x140

    void EndModal(int result) {
        modalFlags &= ~2u;
        modalResult = result;
    }
};

extern "C" {
extern UiManager *g_uiManager;          // RVA 0x2124fc
extern int g_popupOkResult;             // RVA 0x2130e0 (23)
extern int g_popupCancelResult;         // RVA 0x2130e4 (24)
extern int g_popupYesResult;            // RVA 0x2130e8 (27)
extern int g_popupNoResult;             // RVA 0x2130ec (28)
extern int g_popupAbortResult;          // RVA 0x2130f0 (29)
}

class UiPopupWindow {
public:
    unsigned char pad00[0xa4];
    void *m_okButton;           // +0xa4
    void *m_cancelButton;       // +0xa8
    void *m_yesButton;          // +0xac
    void *m_noButton;           // +0xb0
    void *m_abortButton;        // +0xb4

    void HandleKeyDown(UiControl **controlStack, const UiKeyEvent *event);
};

void UiPopupWindow::HandleKeyDown(UiControl **controlStack, const UiKeyEvent *event) {
    if (*controlStack != 0) {
        (*controlStack)->HandleKeyDown(controlStack - 1, event);
    }

    switch (event->scanCode) {
    case 0x01:
        if (m_cancelButton != 0) {
            g_uiManager->EndModal(g_popupCancelResult);
        } else if (m_noButton != 0) {
            g_uiManager->EndModal(g_popupNoResult);
        }
        break;
    case 0x15:
        if (m_yesButton != 0) {
            g_uiManager->EndModal(g_popupYesResult);
        }
        break;
    case 0x1c:
        if (m_okButton != 0) {
            g_uiManager->EndModal(g_popupOkResult);
        } else if (m_yesButton != 0) {
            g_uiManager->EndModal(g_popupYesResult);
        }
        break;
    case 0x1e:
        if (m_abortButton != 0) {
            g_uiManager->EndModal(g_popupAbortResult);
        }
        break;
    case 0x31:
        if (m_noButton != 0) {
            g_uiManager->EndModal(g_popupNoResult);
        }
        break;
    }
}

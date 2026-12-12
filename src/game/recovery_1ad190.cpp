// Clean-room recovery of UiToggleButton::HandleMouseEvent
// Retail GOG 2.1.0.46 DKREIGN.EXE RVA 0x1ad190, size 111 bytes (queue provisional_sub_1ad190).

class UiToggleButton {
public:
    virtual void slot0() = 0;
    virtual void NotifyStateChange(int notificationCode, int eventParam) = 0; // +0x04
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void Redraw(int flags) = 0; // +0x20

    void HandleMouseEvent(int eventCode, int eventParam, int unusedParam);

private:
    int reserved04[8];
    unsigned int controlFlags; // +0x24
};

void UiToggleButton::HandleMouseEvent(int eventCode, int eventParam, int unusedParam) {
    (void)unusedParam;
    switch (eventCode) {
    case 1:
        if ((controlFlags & 0x1000) != 0) {
            controlFlags &= ~0x1000;
            Redraw(0);
            NotifyStateChange(0x12, eventParam);
        }
        break;
    case 2:
        if ((controlFlags & 0x1000) == 0) {
            controlFlags |= 0x1000;
            Redraw(0);
            NotifyStateChange(0x11, eventParam);
        }
        break;
    }
}

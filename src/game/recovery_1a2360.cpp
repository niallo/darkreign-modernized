// GOG 2.1.0.46 DKREIGN.EXE [0x1a2360, 0x1a23f7) (151 bytes).
// Queue provisional symbol: provisional_sub_1a2360.
// UI radio-group event dispatcher: forwards event to target child, updates active selection
// when child's 0x1000 flag is set, updates bound selection index, and notifies parent with code 0xc.

class UiControl {
public:
    virtual void VFunc00();
    virtual void NotifyEvent(int notifyCode, void *eventData);
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void DispatchEvent(UiControl **dispatchPath, int eventId, void *eventData);
    virtual void SetToggleState(int state, void *eventData, int notify);

    UiControl *nextSibling;   // +0x04
    UiControl *firstChild;    // +0x08
    unsigned char pad0c[0x18];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[8];
#endif
    unsigned int flags;       // +0x24
    unsigned char pad28[0x20];
    UiControl *selectedChild; // +0x48
    int *selectedIndexPtr;    // +0x4c

    void HandleRadioGroupEvent(UiControl **dispatchPath, int eventId, void *eventData);
};

void UiControl::HandleRadioGroupEvent(UiControl **dispatchPath, int eventId, void *eventData) {
    UiControl *child = *dispatchPath;
    if (child == 0) {
        return;
    }

    child->DispatchEvent(dispatchPath - 1, eventId, eventData);
    if ((child->flags & 0x1000) == 0) {
        return;
    }

    UiControl *prevSelected = this->selectedChild;
    if (child == prevSelected) {
        return;
    }

    if (prevSelected != 0) {
        prevSelected->SetToggleState(1, eventData, 0);
    }

    this->selectedChild = child;
    int *outIndex = this->selectedIndexPtr;
    if (outIndex != 0) {
        if (child != 0) {
            UiControl *node = this->firstChild;
            int index = 0;
            int found = 0;
            while (node != 0 && !found) {
                if (node == child) {
                    found = 1;
                } else {
                    index++;
                    node = node->nextSibling;
                }
            }
            if (found) {
                *outIndex = index;
            } else {
                *outIndex = -1;
            }
        } else {
            *outIndex = -1;
        }
    }

    this->NotifyEvent(0xc, eventData);
}

// Retail RVA: 0x1a0150 (60 bytes, [0x1a0150, 0x1a018c))
// Provisional queue symbol: provisional_sub_1a0150
// Semantic role: Dispatches a UI control event to its callback, or forwards to parent's virtual OnChildEvent.

class UiControl;

typedef int (__fastcall* UiControlEventCallback)(UiControl* control, int eventCode, void* eventData);

class UiControl {
public:
    virtual void vslot0(void) {}
    virtual void vslot1(void) {}
    virtual void vslot2(void) {}
    virtual void vslot3(void) {}
    virtual void vslot4(void) {}
    virtual void vslot5(void) {}
    virtual void vslot6(void) {}
    virtual void OnChildEvent(UiControl* sender, int eventCode, void* eventData) {}

    int reserved0[9];                 // 0x04..0x27

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_0[12];
#endif
    UiControlEventCallback callback;  // 0x28
    int reserved1[6];                 // 0x2c..0x43
    UiControl* parent;                // 0x44

    void NotifyParent(int eventCode, void* eventData);
};

void UiControl::NotifyParent(int eventCode, void* eventData) {
    if (this->callback != 0) {
        if (this->callback(this, eventCode, eventData) != 0) {
            return;
        }
    }
    if (this->parent != 0) {
        this->parent->OnChildEvent(this, eventCode, eventData);
    }
}

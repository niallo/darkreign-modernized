// Retail provenance: RVA 0x1a9fa0, size 103 B (queue symbol: provisional_sub_1a9fa0)

class UiStepperWidget;

typedef void (__fastcall *UiWidgetCallback)(UiStepperWidget* widget, int message, void* eventData);

struct UiParentControl {
    virtual void vslot_00();
    virtual void vslot_01();
    virtual void vslot_02();
    virtual void vslot_03();
    virtual void vslot_04();
    virtual void vslot_05();
    virtual void vslot_06();
    virtual void OnChildEvent(UiStepperWidget* child, int message, void* eventData); // vtable+0x1c
};

class UiStepperWidget {
public:
    char pad_00[0x28];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_40_0[24];
#endif
    UiWidgetCallback callback; // +0x28
    char pad_2c[0x18];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_68_1[8];
#endif
    UiParentControl* parent;   // +0x44
    char pad_48[0xf0];
    int* valuePtr;             // +0x138
    int limitValue;            // +0x13c
    int stepDelta;             // +0x140

    void HandleEvent(int eventId, void* eventData);
};

void UiStepperWidget::HandleEvent(int eventId, void* eventData)
{
    if (eventId != 0x11) {
        return;
    }

    int* target = valuePtr;
    int step = stepDelta;
    int current = *target;
    int next = current + step;
    int limit = limitValue;

    if (step > 0) {
        if (next > limit) {
            next = limit;
        }
    } else {
        if (next < limit) {
            next = limit;
        }
    }

    if (next != current) {
        *target = next;
        if (parent != 0) {
            parent->OnChildEvent(this, 0xc, eventData);
        }
        if (callback != 0) {
            callback(this, 0xc, eventData);
        }
    }
}

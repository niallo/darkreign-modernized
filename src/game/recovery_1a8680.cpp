// Target: DKREIGN.EXE (GOG 2.1.0.46) RVA 0x1a8680, size 23 bytes
// Queue symbol: provisional_sub_1a8680
// Clean-room reconstruction: dispatches message 0xc to virtual slot 8 (offset 0x20) with argument 0.

class UiPanelEventTarget {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void OnActivate(int flag) = 0;

    void HandleMessage(int param1, int message, int param3);
};

void UiPanelEventTarget::HandleMessage(int param1, int message, int param3)
{
    (void)param1;
    (void)param3;
    if (message == 0xc) {
        OnActivate(0);
    }
}

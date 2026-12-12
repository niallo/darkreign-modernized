// Retail RVA: 0x1a32c0, size: 241 bytes ([0x1a32c0, 0x1a33b1))
// Provisional queue symbol: provisional_sub_1a32c0
// Semantic symbol: ?HandleEvent@UIToggleWidget@@UAEXHPAX0@Z (UIToggleWidget::HandleEvent)
// Target: GOG 2.1.0.46 DKREIGN.EXE (decoded sha256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Compiler profile: vc42-squad
//
// Callee:
// - 0x19ffe0 (?IsHidden@UIWidget@@QAEHXZ, claimed in config/claims.json)

class UIWidget {
public:
    virtual void VSlot00();                         // +0x00
    virtual void NotifyParent(int msg, void *param); // +0x04
    virtual void VSlot08();                         // +0x08
    virtual void VSlot0C();                         // +0x0C
    virtual void VSlot10();                         // +0x10
    virtual void VSlot14();                         // +0x14
    virtual void VSlot18();                         // +0x18
    virtual void VSlot1C();                         // +0x1C
    virtual void Redraw(int flag);                  // +0x20

    UIWidget *nextSibling;      // +0x04
    UIWidget *firstChild;       // +0x08
    UIWidget *parent;           // +0x0C
    int pad10;                  // +0x10
    int viewX;                  // +0x14
    int viewY;                  // +0x18
    int viewWidth;              // +0x1C
    int viewHeight;             // +0x20
    unsigned int widgetFlags;   // +0x24
    unsigned char pad28[0x20];  // +0x28..+0x47

    int IsHidden();
};

class UIToggleWidget : public UIWidget {
public:
    int isActive;               // +0x48
    int stateFlag;              // +0x4C

    virtual void HandleEvent(int eventType, void *param, void *unused);
};

void UIToggleWidget::HandleEvent(int eventType, void *param, void *unused) {
    (void)unused;

    switch (eventType) {
    case 1:
        if (isActive == 1) {
            isActive = 0;
            stateFlag = 0;
            widgetFlags &= ~0x1000u;
            if (!IsHidden()) {
                Redraw(0);
            }
            NotifyParent(0x12, param);
        }
        break;

    case 2:
        if (isActive == 0) {
            isActive = 1;
            stateFlag = 1;
            widgetFlags |= 0x1000u;
            if (!IsHidden()) {
                Redraw(0);
            }
            NotifyParent(0x11, param);
        }
        break;

    case 4:
        if (isActive == 0) {
            isActive = 1;
            stateFlag = 1;
            widgetFlags |= 0x1000u;
            if (!IsHidden()) {
                Redraw(0);
            }
        }
        break;
    }
}

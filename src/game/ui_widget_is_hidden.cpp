// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Retail span: [0x19ffe0, 0x1a000b) (43 bytes)
// Symbol: ?IsHidden@UIWidget@@QAEHXZ (UIWidget::IsHidden)
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Walks the widget's parent chain (+0x0C) and returns 1 if this widget or any
// ancestor lacks the visible flag bit (0x2000) in widgetFlags (+0x24), else 0.

class UIWidget {
public:
    void *vtable;                // +0x00
    UIWidget *nextSibling;       // +0x04
    UIWidget *firstChild;        // +0x08
    UIWidget *parent;            // +0x0C
    int reserved10[5];           // +0x10..+0x23
    unsigned int widgetFlags;    // +0x24 (bit 0x2000 = visible)

    int IsHidden();
};

int UIWidget::IsHidden() {
    int hidden = 0;
    UIWidget *widget = this;
    while (widget && !hidden) {
        if (!(widget->widgetFlags & 0x2000)) {
            hidden = 1;
        } else {
            widget = widget->parent;
        }
    }
    return hidden;
}

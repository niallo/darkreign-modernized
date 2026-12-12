// Recovered from GOG 2.1.0.46 DKREIGN.EXE (decoded sha256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Unit: 0x1ae010 (87 B, [0x1ae010, 0x1ae067))
// Symbol: ?attach@MenuDialog@@QAEXPAUMenuButton@@H@Z

struct MenuDialog;

struct PanelLink {
    void *vtable;           // +0x00
    PanelLink *nextSibling; // +0x04
    PanelLink *firstChild;  // +0x08
    PanelLink *parent;      // +0x0c

    void attach(PanelLink *child); // RVA 0x1a0010 (?attach@PanelLink@@QAEXPAU1@@Z)
};

struct MenuButton : PanelLink {
    int rectVtable;         // +0x10
    int x;                  // +0x14
    int y;                  // +0x18
    int width;              // +0x1c
    int height;             // +0x20
    unsigned char pad24[0x20];
    MenuDialog *owner;      // +0x44
};

struct MenuDialog : PanelLink {
    unsigned char pad10[0x8c];
    int nextButtonX;        // +0x9c
    int nextButtonY;        // +0xa0
    MenuButton *buttons[1]; // +0xa4

    void attach(MenuButton *button, int index);
};

void MenuDialog::attach(MenuButton *button, int index) {
    if (button->x == 0 && button->y == 0) {
        button->x = nextButtonX - button->width;
        button->y = nextButtonY - button->height;
        nextButtonX -= button->width;
    }
    button->owner = this;
    PanelLink::attach(button);
    buttons[index] = button;
}

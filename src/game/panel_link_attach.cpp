// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x1a0010, 0x1a005f) (79 bytes).
// Existing binding symbol: ?attach@PanelLink@@QAEXPAU1@@Z.
// Attaches a child PanelLink node to this parent (or prepends it to g_uiManager->rootPanel
// when this == NULL), sets child->parent = this, and increments g_uiManager->panelCount.

struct PanelLink {
    void *vtable;           // +0x00
    PanelLink *nextSibling; // +0x04
    PanelLink *firstChild;  // +0x08
    PanelLink *parent;      // +0x0c

    void attach(PanelLink *child);
};

struct UiManager {
    unsigned char unknownPrefix[0x04];
    PanelLink *rootPanel; // +0x04
    int panelCount;       // +0x08
};

extern "C" UiManager *g_uiManager;

void PanelLink::attach(PanelLink *child)
{
    UiManager *manager = g_uiManager;
    child->parent = this;
    if (!this) {
        child->nextSibling = manager->rootPanel;
        manager->rootPanel = child;
    } else if (firstChild) {
        PanelLink *cursor = firstChild;
        while (cursor->nextSibling) {
            cursor = cursor->nextSibling;
        }
        cursor->nextSibling = child;
    } else {
        firstChild = child;
    }
    manager->panelCount++;
}

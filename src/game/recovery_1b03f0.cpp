// Clean-room recovery of UiFocusManager::AdvanceFocusForward
// Retail GOG 2.1.0.46 DKREIGN.EXE RVA 0x1b03f0, size 89 bytes (queue provisional_sub_1b03f0).

struct UiFocusContainer;

struct UiFocusControl {
    void *vtable;
    UiFocusControl *nextSibling; // +0x04
    int reserved08;              // +0x08
    UiFocusContainer *parent;    // +0x0c
    int reserved10[5];
    unsigned int controlFlags;   // +0x24
};

struct UiFocusContainer {
    int reserved00[2];
    UiFocusControl *firstChild;  // +0x08
};

struct UiFocusRenderer {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void ClearFocusHighlight(int surfaceHandle, void *focusBounds) = 0; // +0x30
};

class UiFocusManager {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void SetFocusedControl(UiFocusControl *control, int notify) = 0; // +0x64

    void AdvanceFocusForward();

private:
    int reserved04[35];
    int surfaceHandle;            // +0x90
    UiFocusControl *focusedChild; // +0x94
    UiFocusRenderer *renderer;    // +0x98
    int reserved9c[3];
    int focusBounds[4];           // +0xa8
};

void UiFocusManager::AdvanceFocusForward() {
    UiFocusControl *start = focusedChild;
    if (start == 0) {
        return;
    }
    UiFocusControl *cur = start;
    do {
        cur = cur->nextSibling;
        if (cur == 0) {
            cur = start->parent->firstChild;
        }
        if (start == cur) {
            return;
        }
    } while ((cur->controlFlags & 0x8000) == 0);

    if (start != cur) {
        renderer->ClearFocusHighlight(surfaceHandle, focusBounds);
        SetFocusedControl(cur, 1);
    }
}

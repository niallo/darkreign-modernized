// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1a2f40..0x1a32bc.
// Queue provenance: provisional_sub_1a2f40. vc42-squad.
// Layout follows the admitted adjacent UIToggleWidget::HandleEvent body.
// No shared header currently owns UIWidget; promotion is outside lane scope.
// ABI: ECX receiver; three stack arguments; every return pops 12 bytes.
// The optional handler is read at *handler; its virtual +0x14 receives the
// preceding link word, event type and event pointer. Virtual +0x04 notifies
// the parent (0x11 activation, 0x12 deactivation); +0x20 redraws with zero.
// Input bits retain observed meanings only: 1 latching, 2 release/drag mode,
// 4 permits deactivation on press. Bounds are signed and half-open.
// Behavioral review: emitted 880 B versus retail 892 B. Differences comprise
// independent active/preview store ordering (no intervening call/read), y-test
// register allocation, equivalent !(isActive == 1) calculation, shorter branch
// encodings and relocated internal switch table. Virtual call order, cached
// dispatch-table use across calls, reloads after calls and all field effects
// agree in the aligned instruction diff. No external direct dependencies.
// Signed coordinate additions use the pinned VC4.2 32-bit wrapping behavior.
// Required runtime differential: 32 seeds, zero divergences (11 clean returns,
// 21 matching faults, zero callee invocations); virtual paths additionally
// reviewed instruction-by-instruction, not established by random coverage.
struct TogglePointerEvent { unsigned kind; int x, y; unsigned reserved; unsigned buttons; };
class UIWidget {
public:
    virtual void VSlot00();
    virtual void NotifyParent(int message, void *parameter);
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void ForwardInput(void *link, int eventType, TogglePointerEvent *event);
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void Redraw(int flag);
    UIWidget *nextSibling, *firstChild, *parent;
    int reserved10;
    int viewX, viewY, viewWidth, viewHeight;
    unsigned widgetFlags;
    unsigned reserved28[8];
};
class UIToggleWidget : public UIWidget {
public:
    int isActive, stateFlag;
    unsigned inputFlags;
    void ProcessPointerInput(UIWidget **handler, int eventType, TogglePointerEvent *event);
};

void UIToggleWidget::ProcessPointerInput(UIWidget **handler, int eventType, TogglePointerEvent *event) {
    if (*handler) {
        (*handler)->ForwardInput(handler - 1, eventType, event);
        return;
    }
    switch (eventType) {
    case 1:
        if (!(widgetFlags & 0x400)) {
            widgetFlags |= 0x400;
            if (event->buttons & 3) {
                widgetFlags |= 0x1000;
                isActive = stateFlag = 1;
                NotifyParent(0x11, event);
            }
            Redraw(0);
        }
        break;
    case 2:
        if (widgetFlags & 0x400) {
            if (!(inputFlags & 1) && isActive == 1) {
                isActive = stateFlag = 0;
                widgetFlags &= ~0x1000;
            }
            widgetFlags &= ~0x400;
            Redraw(0);
        }
        break;
    case 3: case 7:
        if (widgetFlags & 1) break;
        if (!(widgetFlags & 0x400)) widgetFlags |= 0x400;
        if (!(inputFlags & 1)) {
            widgetFlags |= 0x1000;
            if (!isActive) {
                isActive = stateFlag = 1;
                Redraw(0);
            }
            NotifyParent(0x11, event);
        } else if (!isActive) {
            widgetFlags |= 0x1000;
            if (!(inputFlags & 2)) isActive = 1;
            stateFlag = 1;
            Redraw(0);
            if (!(inputFlags & 2)) NotifyParent(0x11, event);
        } else if (inputFlags & 4) {
            widgetFlags &= ~0x1000;
            if (!(inputFlags & 2)) isActive = 0;
            stateFlag = 0;
            Redraw(0);
            if (!(inputFlags & 2)) NotifyParent(0x12, event);
        }
        break;
    case 4: case 8:
        if (widgetFlags & 1) break;
        if (!(inputFlags & 1)) {
            if (isActive == 1) {
                isActive = stateFlag = 0;
                widgetFlags &= ~0x1000;
                Redraw(0);
                NotifyParent(0x12, event);
            }
        } else {
            if ((inputFlags & 2) && viewX <= event->x && viewX + viewWidth > event->x &&
                viewY <= event->y && viewY + viewHeight > event->y) {
                if (!isActive) {
                    isActive = stateFlag = 1;
                    widgetFlags |= 0x1000;
                    Redraw(0);
                    NotifyParent(0x11, event);
                } else {
                    isActive = stateFlag = 0;
                    widgetFlags &= ~0x1000;
                    Redraw(0);
                    NotifyParent(0x12, event);
                }
            }
            stateFlag = isActive;
        }
        break;
    case 9:
        if ((widgetFlags & 1) || !(inputFlags & 1) || !(inputFlags & 2)) break;
        if (viewX <= event->x && viewX + viewWidth > event->x &&
            viewY <= event->y && viewY + viewHeight > event->y) {
            if ((event->buttons & 3) && stateFlag == isActive) {
                stateFlag = (isActive == 1) ? 0 : 1;
                Redraw(0);
            }
        } else if ((event->buttons & 3) && stateFlag != isActive) {
            stateFlag = isActive;
            Redraw(0);
        }
        break;
    }
}

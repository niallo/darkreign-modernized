// Recovered from GOG 2.1.0.46 DKREIGN.EXE span [0x1ad200, 0x1ad3a9) (425 bytes).
// Queue symbol: provisional_sub_1ad200
// Semantic identity: TiDial::HandleEvent(TiControl **, int, TiEvent *)
// Vtable slot +0x14 for the IfTactics level/dial gauge control (adjacent to TiDial::Draw at 0x1acfe0).

struct TiEvent {
    unsigned int eventType; // +0x00
    int x;                  // +0x04
    int y;                  // +0x08
    unsigned int reserved0c;// +0x0c
    unsigned int buttons;   // +0x10
};

struct TiPoint {
    const void **vtable;    // +0x00
    int x;                  // +0x04
    int y;                  // +0x08
};

class TiControl;

class TiNode {
public:
    virtual void Destroy(int flags);                                                // +0x00
    virtual void Notify(int eventType, TiEvent *event);                             // +0x04
    virtual void Slot08();                                                          // +0x08
    virtual void Slot0c();                                                          // +0x0c
    virtual void Slot10();                                                          // +0x10
    virtual void HandleEvent(TiControl **targetStack, int eventType, TiEvent *ev);  // +0x14
    virtual void Slot18();                                                          // +0x18
    virtual void Slot1c();                                                          // +0x1c
    virtual void Draw(int drawArg);                                                 // +0x20

    void *next;             // +0x04
    void *children;         // +0x08
    unsigned int nodeFlags; // +0x0c
};

class TiControl : public TiNode, public TiPoint {
public:
    int width;                       // +0x1c
    int height;                      // +0x20
    unsigned int controlFlags;       // +0x24 (bit 0x400 = highlighted, bit 0x1000 = active)
    unsigned char controlRest[0x20]; // +0x28..+0x47
};

class TiDial : public TiControl {
public:
    unsigned char images[0xc0]; // +0x48..+0x107 (4 x 0x30 image descriptors)
    int *levelPtr;              // +0x108
    int currentLevel;           // +0x10c
    int minLevel;               // +0x110
    int maxLevel;               // +0x114
    int field118;               // +0x118
    int fillOriginX;            // +0x11c
    int fillOriginY;            // +0x120
    int field124;               // +0x124
    int stepX;                  // +0x128
    int stepY;                  // +0x12c

    virtual void HandleEvent(TiControl **targetStack, int eventType, TiEvent *event);
};

void TiDial::HandleEvent(TiControl **targetStack, int eventType, TiEvent *event) {
    if (*targetStack != 0) {
        (*targetStack)->HandleEvent(targetStack - 1, eventType, event);
        return;
    }

    switch (eventType) {
    case 1:
        controlFlags |= 0x400;
        Draw(0);
        break;

    case 2:
        controlFlags &= ~0x400;
        Draw(0);
        break;

    case 3:
    case 9:
        if ((event->buttons & 1) != 0) {
            if ((controlFlags & 0x1000) != 0) {
                const TiPoint *basePos = static_cast<const TiPoint *>(this);
                int relX = event->x - basePos->x - fillOriginX;
                int relY = event->y - fillOriginY - basePos->y;

                if (stepY != 0) {
                    currentLevel = relY + stepY;
                    currentLevel /= stepY;
                    currentLevel = (currentLevel < minLevel)
                                       ? minLevel
                                       : ((currentLevel > maxLevel) ? maxLevel : currentLevel);
                    if (*levelPtr != currentLevel) {
                        *levelPtr = currentLevel;
                        Draw(0);
                        Notify(12, event);
                    }
                } else if (stepX != 0) {
                    currentLevel = (fillOriginX - stepX / 2) + relX;
                    currentLevel /= stepX;
                    currentLevel = (currentLevel < minLevel)
                                       ? minLevel
                                       : ((currentLevel > maxLevel) ? maxLevel : currentLevel);
                    if (*levelPtr != currentLevel) {
                        *levelPtr = currentLevel;
                        Draw(0);
                        Notify(12, event);
                    }
                }
            } else {
                controlFlags |= 0x1000;
                *levelPtr = currentLevel;
                Draw(0);
            }
        }
        break;
    }
}

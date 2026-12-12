// Retail provenance: RVA 0x1aa0f0, size 111 B (queue symbol: provisional_sub_1aa0f0)

class UiToggleWidget;

struct UiPointerEvent {
    int reserved;
    int x;
    int y;
};

typedef void (__fastcall *UiToggleCallback)(UiToggleWidget* widget, int message, UiPointerEvent* eventData);

class UiToggleWidget {
public:
    char pad_00[0x14];
    int left;                  // +0x14
    int top;                   // +0x18
    int width;                 // +0x1c
    int height;                // +0x20
    int pad_24;
    UiToggleCallback callback; // +0x28
    char pad_2c[0x10c];
    int* valuePtr;             // +0x138
    int pressValue;            // +0x13c
    int releaseValue;          // +0x140

    void HandlePointerEvent(int eventId, UiPointerEvent* eventData);
};

void UiToggleWidget::HandlePointerEvent(int eventId, UiPointerEvent* eventData)
{
    if (eventData->x >= left && eventData->x < left + width &&
        eventData->y >= top && eventData->y < top + height) {
        if (eventId == 0x11) {
            *valuePtr = pressValue;
        } else if (eventId == 0x12) {
            *valuePtr = releaseValue;
        }
    }
    if (callback != 0) {
        callback(this, 0xc, eventData);
    }
}

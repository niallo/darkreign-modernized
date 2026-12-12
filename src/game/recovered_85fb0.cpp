#include "win32_shims/windows.h"

#include "graph.h"

extern "C" {
extern int g_mouseCursorVisible;
extern GraphBitmap g_mouseCursorBitmap;
extern int g_mouseHotSpotX;
extern int g_mouseHotSpotY;
extern int g_mouseMinimumX;
extern int g_mouseMinimumY;
extern int g_mouseMaximumX;
extern int g_mouseMaximumY;
extern int g_mouseFrozenX;
extern int g_mouseFrozenY;
extern int g_mousePositionFrozen;
extern int g_mouseVirtualX;
extern int g_mouseVirtualY;

int __fastcall Video_IsFullscreen();
void __fastcall Video_GetClientBounds(RECT *bounds);

void __fastcall Mouse_SetClipBounds(int minimumX, int minimumY, int maximumX, int maximumY);

void __fastcall Mouse_SetPosition(int x, int y);

#include "mouse_poll.h"

static inline void clampPoint(LONG *x, LONG *y) {
    if (*x < g_mouseMinimumX)
        *x = g_mouseMinimumX;
    if (*x > g_mouseMaximumX)
        *x = g_mouseMaximumX;
    if (*y < g_mouseMinimumY)
        *y = g_mouseMinimumY;
    if (*y > g_mouseMaximumY)
        *y = g_mouseMaximumY;
}

void __fastcall Mouse_TranslatePollPoint(LONG *x, LONG *y);

extern int g_mouseState30c778;

void __fastcall Mouse_SamplePollPoint(LONG *x, LONG *y, int *buttons);

extern MouseEventQueue g_mouseEventQueue;

int __fastcall Mouse_PopPacket(MousePollPacket *packet);

int __fastcall Mouse_QueuePacket(MouseEventQueue *queue, const MousePollPacket *packet);

int __fastcall Mouse_PeekPacket(MousePollPacket *packet);

void __fastcall Mouse_ClearPacketQueue();

void __fastcall Mouse_SetCursorBitmap(unsigned char *pixels, int width, int hotSpotX, int hotSpotY);

void __fastcall Mouse_GetCursor(GraphBitmap **bitmap, int *x, int *y);

void __fastcall Mouse_FreezeCursor();

int __fastcall Mouse_ShowCursor();

int __fastcall Mouse_HideCursor();

int __fastcall Mouse_SetCursorVisible(int visible);

int __fastcall Mouse_IsCursorVisible();
}

struct MouseInputDevice;

struct MouseDeviceObjectData {
    DWORD dwOfs;
    DWORD dwData;
    DWORD dwTimeStamp;
    DWORD dwSequence;
};

struct MouseInputPropertyHeader {
    DWORD size;
    DWORD headerSize;
    DWORD object;
    DWORD scope;
};

struct MouseInputDwordProperty {
    MouseInputPropertyHeader header;
    DWORD value;
};

struct MouseInputDeviceMethods {
    void *methodsThroughGetProperty[6];
    HRESULT (WINAPI *setProperty)(MouseInputDevice *, const GUID *, const MouseInputPropertyHeader *);
    HRESULT (WINAPI *acquire)(MouseInputDevice *);
    HRESULT (WINAPI *unacquire)(MouseInputDevice *);
    void *getDeviceState;
    HRESULT (WINAPI *getDeviceData)(MouseInputDevice *, DWORD, MouseDeviceObjectData *, LPDWORD, DWORD);
    void *setDataFormat;
    HRESULT (WINAPI *setEventNotification)(MouseInputDevice *, HANDLE);
};

struct MouseInputDevice {
    const MouseInputDeviceMethods *methods;
};

extern "C" {
extern int g_mouseEventsInitialized;
extern HANDLE g_mouseEvent;
extern MouseInputDevice *g_mouseInputDevice;

void __fastcall Mouse_ShutdownEvents();

int __fastcall Mouse_AreEventsInitialized();

extern HRESULT g_mouseEventResult;
extern int g_mouseState30c778;
extern int g_mouseState30c010;
extern int g_mouseState30c014;
extern int g_mouseState30c018;
extern int g_mouseState30c788;
extern int g_mouseState30c78c;
extern int g_mouseState30c790;
extern int g_mouseState30c008;
extern int g_mouseState30c794;

#include "input_device.h"

unsigned char __cdecl Game_Report(int category, const char *format, ...);
extern const char *g_reportFile;
extern int g_reportLine;
extern const char g_mouseCreateEventFile[];
extern const char g_mouseCreateEventFormat[];
extern const char g_mouseSetNotificationFile[];
extern const char g_mouseSetNotificationFormat[];
extern const char g_mouseSetPropertyFile[];
extern const char g_mouseSetPropertyFormat[];

void __fastcall Mouse_SetupEvents();

void __fastcall Mouse_Acquire();

void __fastcall Mouse_Unacquire();

HANDLE *__fastcall Mouse_GetEventHandleSlot();
}

extern "C" {
unsigned __fastcall Key_GetModifiers();
void __fastcall Mouse_HandleSecondaryButton(MouseDeviceObjectData data);
}
static inline void movePointer(LONG x, LONG y) {
    if (Video_IsFullscreen()) {
        g_mouseVirtualX = x;
        g_mouseVirtualY = y;
        if (x < g_mouseMinimumX)
            g_mouseVirtualX = g_mouseMinimumX;
        const int maxX = g_mouseMaximumX;
        if (g_mouseVirtualX > maxX)
            g_mouseVirtualX = maxX;
        if (y < g_mouseMinimumY)
            g_mouseVirtualY = g_mouseMinimumY;
        if (g_mouseVirtualY > g_mouseMaximumY)
            g_mouseVirtualY = g_mouseMaximumY;
    } else {
        RECT bounds;
        Video_GetClientBounds(&bounds);
        x += static_cast<unsigned>(bounds.left);
        y += static_cast<unsigned>(bounds.top);
        SetCursorPos(x, y);
    }
}

extern "C" void __fastcall Mouse_PollEvents();

extern "C" void __fastcall Mouse_HandleSecondaryButton(MouseDeviceObjectData data);

extern "C" {
// Inferred name. Retail reads and stores each bound in sequence; output
// pointers may alias each other or the Mouse globals. Do not snapshot all bounds.
void __fastcall Mouse_GetClipBounds(int *minimumX, int *minimumY, int *maximumX, int *maximumY) {
    *minimumX = g_mouseMinimumX;
    *minimumY = g_mouseMinimumY;
    *maximumX = g_mouseMaximumX;
    *maximumY = g_mouseMaximumY;
}

}

#include "input_device.h"

extern "C" {
InputDevice *g_inputMouseDevice;

InputDevice *__fastcall Input_GetMouseDevice() {
    return g_inputMouseDevice;
}
}

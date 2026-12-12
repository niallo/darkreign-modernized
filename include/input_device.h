#pragma once

struct InputDevice;

extern "C" {
extern InputDevice *g_inputMouseDevice;
InputDevice *__fastcall Input_GetMouseDevice();
InputDevice *__fastcall Input_GetKeyboardDevice();
}

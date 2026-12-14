#pragma once

#include <SDL3/SDL.h>

extern "C" {

bool dr_range_key();
bool dr_range_focused();
using ZoomHandler = bool (*)(double scale, int x, int y);
void dr_sdl_input_set_zoom_handler(ZoomHandler handler);
enum class PanAction { MiddleDown, MiddleMove, MiddleUp, Scroll, StopInertia, Cancel };
using PanHandler = bool (*)(PanAction action, double dx, double dy, int x, int y);
void dr_sdl_input_set_pan_handler(PanHandler handler);
enum class HotkeyAction { SaveBookmark, JumpBookmark, JumpAlert };
using HotkeyHandler = bool (*)(HotkeyAction action, int slot);
void dr_sdl_input_set_hotkey_handler(HotkeyHandler handler);
void dr_sdl_input_set_renderer(SDL_Window *window, SDL_Renderer *renderer, int logicalW, int logicalH);
void dr_sdl_input_process_event(const SDL_Event *ev);
void dr_sdl_input_load_script(const char *scriptSpec);
void dr_sdl_input_run_script_for_tick(unsigned tick);
void dr_sdl_input_run_script_for_frame(unsigned tick, unsigned flip);

}  // extern "C"

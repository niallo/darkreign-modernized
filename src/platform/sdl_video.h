#pragma once

#include <cstdint>

extern "C" {

// Both pointers start at the battlefield's top-left pixel (screen 0,32).
// Native pixels remain valid until the next submission. The logical copy
// is sampled immediately before the HUD and software cursor are drawn.
void dr_sdl_video_world(const unsigned char *native, int stride, int span,
                        const unsigned char *fallback, int pitch);
// Mask the software cursor or the interior of a panel, even if the palette
// index is unchanged.
void dr_sdl_video_world_cursor(const unsigned char *pixels, int stride, int x, int y);
void dr_sdl_video_world_panel(int left, int top, int right, int bottom);
void dr_sdl_video_movie_area(int width, int height);
void dr_sdl_video_configure(int headless, unsigned screenshotFrame, const char *screenshotOutPath);
int dr_sdl_video_is_headless(void);
void dr_sdl_video_set_start_fullscreen(int fullscreen);
int dr_sdl_video_toggle_fullscreen(void);
int dr_sdl_video_is_fullscreen(void);
void dr_sdl_video_reset_targets(void);
void dr_sdl_video_on_window_resized(void);
int dr_sdl_video_get_screenshot_saved(void);
unsigned dr_sdl_video_get_flip_count(void);
int dr_platform_should_quit(void);
void dr_platform_poll_events(void);
void dr_sdl_video_request_quit(void);

}  // extern "C"

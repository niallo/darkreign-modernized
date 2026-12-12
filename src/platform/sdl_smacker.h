#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Exact 0x378-byte RAD Smacker header layout read directly by Dark Reign
// (see src/redsmk_movie_loop.cpp and port/overrides/recovery_18b510.cpp).
struct DrSmackerHeader {
    uint32_t version;           // +0x00 ('SMK2')
    uint32_t width;             // +0x04
    uint32_t height;            // +0x08
    uint32_t frames;            // +0x0c
    uint8_t reserved0[0x58];    // +0x10..+0x67
    uint32_t newPalette;        // +0x68 (non-zero when palette updated)
    uint8_t palette[0x300];     // +0x6c..+0x36b (256 * RGB 0..255)
    uint8_t reserved1[0x8];     // +0x36c..+0x373
    uint32_t frameNum;          // +0x374 (0-based current frame index)
};

// Direct C entry points (also exposed through the 7 g_smacker* IAT pointers)
void *dr_smack_open(const char *path, unsigned long flags, long extraBuf);
unsigned long dr_smack_copy_to_buffer(void *movie,
                                      unsigned long left,
                                      unsigned long top,
                                      unsigned long pitch,
                                      unsigned long destHeight,
                                      void *pixels,
                                      unsigned long flags);
unsigned long dr_smack_do_frame(void *movie);
void dr_smack_next_frame(void *movie);
void dr_smack_goto(void *movie, unsigned long frame);
unsigned long dr_smack_wait(void *movie);
void dr_smack_close(void *movie);

// Telemetry for CTest verification
uint32_t dr_sdl_smacker_get_opens(void);
uint32_t dr_sdl_smacker_get_frames_decoded(void);
uint64_t dr_sdl_smacker_get_audio_bytes(void);
void dr_sdl_smacker_reset_stats(void);

#ifdef __cplusplus
}
#endif

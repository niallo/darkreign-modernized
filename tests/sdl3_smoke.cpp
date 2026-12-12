#include <SDL3/SDL.h>
#include <vorbis/codec.h>
#include <vorbis/vorbisfile.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <vector>

static constexpr int kWidth  = 640;
static constexpr int kHeight = 480;

static void build_test_palette(uint32_t palette[256], int frame) {
    for (int i = 0; i < 256; ++i) {
        uint8_t r = static_cast<uint8_t>((i + frame * 16) & 0xFF);
        uint8_t g = static_cast<uint8_t>((i * 2) & 0xFF);
        uint8_t b = static_cast<uint8_t>((255 - i) & 0xFF);
        palette[i] = (0xFFu << 24) | (static_cast<uint32_t>(r) << 16)
                   | (static_cast<uint32_t>(g) << 8) | static_cast<uint32_t>(b);
    }
}

static void fill_indexed_frame(uint8_t *indexed, int frame) {
    for (int y = 0; y < kHeight; ++y) {
        uint8_t *row = indexed + y * kWidth;
        for (int x = 0; x < kWidth; ++x) {
            row[x] = static_cast<uint8_t>((x + y + frame * 4) & 0xFF);
        }
    }
}

int main(int argc, char **argv) {
    int smoke_frames = 5;
    bool show_window = false;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--smoke-frames") == 0 && i + 1 < argc) {
            smoke_frames = atoi(argv[++i]);
            if (smoke_frames < 1) {
                fprintf(stderr, "invalid --smoke-frames value\n");
                return 2;
            }
        } else if (strcmp(argv[i], "--visible") == 0) {
            show_window = true;
        } else {
            fprintf(stderr, "usage: %s [--smoke-frames N] [--visible]\n", argv[0]);
            return 2;
        }
    }

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_WindowFlags win_flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (!show_window) {
        win_flags |= SDL_WINDOW_HIDDEN;
    }

    SDL_Window *window = SDL_CreateWindow("Dark Reign SDL3 Smoke", kWidth, kHeight, win_flags);
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, "metal");
    if (!renderer) {
        renderer = SDL_CreateRenderer(window, NULL);
    }
    if (!renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    if (!SDL_SetRenderLogicalPresentation(renderer, kWidth, kHeight, SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        fprintf(stderr, "SDL_SetRenderLogicalPresentation failed: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_Texture *texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_XRGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        kWidth,
        kHeight
    );
    if (!texture) {
        fprintf(stderr, "SDL_CreateTexture failed: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    /* Initialize SDL3 audio playback stream (22050 Hz stereo S16, Miles default). */
    SDL_AudioSpec audio_spec;
    audio_spec.format   = SDL_AUDIO_S16;
    audio_spec.channels = 2;
    audio_spec.freq     = 22050;

    SDL_AudioStream *audio_stream = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
        &audio_spec,
        NULL,
        NULL
    );
    bool audio_ready = (audio_stream != NULL);
    if (audio_ready) {
        int16_t silence[512];
        memset(silence, 0, sizeof(silence));
        SDL_PutAudioStreamData(audio_stream, silence, sizeof(silence));
        SDL_ResumeAudioStreamDevice(audio_stream);
    }

    std::vector<uint8_t> indexed(static_cast<size_t>(kWidth * kHeight));
    uint32_t palette[256];

    for (int frame = 0; frame < smoke_frames; ++frame) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) {
                frame = smoke_frames;
                break;
            }
        }

        build_test_palette(palette, frame);
        fill_indexed_frame(indexed.data(), frame);

        void *pixels = NULL;
        int pitch = 0;
        if (!SDL_LockTexture(texture, NULL, &pixels, &pitch)) {
            fprintf(stderr, "SDL_LockTexture failed: %s\n", SDL_GetError());
            if (audio_stream) SDL_DestroyAudioStream(audio_stream);
            SDL_DestroyTexture(texture);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 1;
        }

        for (int y = 0; y < kHeight; ++y) {
            uint32_t *dst = reinterpret_cast<uint32_t *>(
                static_cast<uint8_t *>(pixels) + static_cast<size_t>(y * pitch)
            );
            const uint8_t *src = indexed.data() + y * kWidth;
            for (int x = 0; x < kWidth; ++x) {
                dst[x] = palette[src[x]];
            }
        }
        SDL_UnlockTexture(texture);

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

    const char *renderer_name = SDL_GetRendererName(renderer);
    const char *vorbis_ver = vorbis_version_string();
    printf("dr-sdl3-smoke: PASS (renderer=%s, frames=%d, audio=%s, vorbis=%s)\n",
           renderer_name ? renderer_name : "unknown",
           smoke_frames,
           audio_ready ? "ok" : "unavailable",
           vorbis_ver ? vorbis_ver : "unknown");

    if (audio_stream) {
        SDL_DestroyAudioStream(audio_stream);
    }
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "sdl_smacker.h"
#include "sdl_video.h"
#include "vfs.h"

extern "C" {
#include "smacker.h"
}

#include <SDL3/SDL.h>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {

static_assert(sizeof(DrSmackerHeader) == 0x378, "DrSmackerHeader must match retail 0x378-byte SmackerMovie prefix");

struct DrSmackerHandle {
    DrSmackerHeader hdr;

    smk handle = nullptr;
    double usPerFrame = 66666.666; // default 15 fps
    uint64_t lastFrameNs = 0;

    uint8_t *destPixels = nullptr;
    uint32_t destX = 0;
    uint32_t destY = 0;
    uint32_t destPitch = 0;
    uint32_t destHeight = 0;
    uint32_t copyFlags = 0;

    uint8_t audioTrackMask = 0;
    uint8_t audioChannels[7] = {};
    uint8_t audioBitdepth[7] = {};
    unsigned long audioRate[7] = {};
    int activeAudioTrack = -1;
    SDL_AudioStream *audioStream = nullptr;

    bool atEnd = false;
};

std::atomic<uint32_t> g_smkOpens{0};
std::atomic<uint32_t> g_smkFramesDecoded{0};
std::atomic<uint64_t> g_smkAudioBytes{0};

bool isHeadlessTimingMode() {
    if (dr_sdl_video_is_headless()) return true;
    const char *vd = SDL_GetHint(SDL_HINT_VIDEO_DRIVER);
    if (vd && std::strcmp(vd, "dummy") == 0) {
        return true;
    }
    return false;
}

void syncPaletteFromLibsmacker(DrSmackerHandle *m, bool forceNew) {
    const unsigned char *pal = smk_get_palette(m->handle);
    if (!pal) {
        m->hdr.newPalette = 0;
        return;
    }
    if (forceNew || std::memcmp(m->hdr.palette, pal, 768) != 0) {
        std::memcpy(m->hdr.palette, pal, 768);
        m->hdr.newPalette = 1;
    } else {
        m->hdr.newPalette = 0;
    }
}

void pushFrameAudio(DrSmackerHandle *m) {
    if (!m || !m->handle || m->activeAudioTrack < 0) {
        return;
    }
    unsigned char track = static_cast<unsigned char>(m->activeAudioTrack);
    const unsigned char *pcm = smk_get_audio(m->handle, track);
    unsigned long pcmBytes = smk_get_audio_size(m->handle, track);
    if (!pcm || pcmBytes == 0) {
        return;
    }
    g_smkAudioBytes.fetch_add(pcmBytes, std::memory_order_relaxed);
    if (m->audioStream) {
        SDL_PutAudioStreamData(m->audioStream, pcm, static_cast<int>(pcmBytes));
    }
}

void openAudioStreamIfAvailable(DrSmackerHandle *m, unsigned long flags) {
    // flags == 0xfe000 or 0: enable track 0 if present in the SMK file
    (void)flags;
    for (int t = 0; t < 7; ++t) {
        if ((m->audioTrackMask & (1u << t)) && m->audioRate[t] > 0 && m->audioChannels[t] > 0) {
            m->activeAudioTrack = t;
            smk_enable_audio(m->handle, static_cast<unsigned char>(t), 1);

            if (SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO) {
                SDL_AudioSpec srcSpec{};
                srcSpec.format = (m->audioBitdepth[t] == 16) ? SDL_AUDIO_S16 : SDL_AUDIO_U8;
                srcSpec.channels = static_cast<int>(m->audioChannels[t]);
                srcSpec.freq = static_cast<int>(m->audioRate[t]);
                m->audioStream = SDL_OpenAudioDeviceStream(
                    SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &srcSpec, nullptr, nullptr);
                if (m->audioStream) {
                    SDL_ResumeAudioStreamDevice(m->audioStream);
                }
            }
            break;
        }
    }
}

} // namespace

extern "C" {

void *dr_smack_open(const char *path, unsigned long flags, long extraBuf) {
    (void)extraBuf;
    if (!path || !path[0]) {
        return nullptr;
    }

    std::string resolved = dr_vfs_resolve_read(path);
    const char *openPath = resolved.empty() ? path : resolved.c_str();

    smk handle = smk_open_file(openPath, SMK_MODE_MEMORY);
    if (!handle) {
        return nullptr;
    }

    unsigned long frame = 0, frameCount = 0;
    double usf = 66666.666;
    unsigned long w = 0, h = 0;
    unsigned char yScale = 0;
    smk_info_all(handle, &frame, &frameCount, &usf);
    smk_info_video(handle, &w, &h, &yScale);

    if (w == 0 || h == 0 || frameCount == 0) {
        smk_close(handle);
        return nullptr;
    }

    auto *m = new DrSmackerHandle();
    std::memset(&m->hdr, 0, sizeof(m->hdr));
    m->handle = handle;
    m->hdr.version = 0x324b4d53u; // 'SMK2'
    m->hdr.width = static_cast<uint32_t>(w);
    m->hdr.height = static_cast<uint32_t>(h);
    m->hdr.frames = static_cast<uint32_t>(frameCount);
    m->hdr.frameNum = 0;
    m->usPerFrame = (usf > 1000.0 && usf < 1000000.0) ? usf : 66666.666;

    smk_info_audio(handle, &m->audioTrackMask, m->audioChannels, m->audioBitdepth, m->audioRate);
    smk_enable_video(handle, 1);
    openAudioStreamIfAvailable(m, flags);

    char rc = smk_first(handle);
    if (rc < 0) {
        if (m->audioStream) {
            SDL_DestroyAudioStream(m->audioStream);
        }
        smk_close(handle);
        delete m;
        return nullptr;
    }

    syncPaletteFromLibsmacker(m, true);
    m->lastFrameNs = SDL_GetTicksNS();
    g_smkOpens.fetch_add(1, std::memory_order_relaxed);
    std::fprintf(stderr, "[smk] open %s (%ux%u, frames=%u, audioMask=0x%02x)\n",
                 path, m->hdr.width, m->hdr.height, m->hdr.frames, m->audioTrackMask);
    return m;
}

unsigned long dr_smack_copy_to_buffer(void *movieVoid,
                                      unsigned long left,
                                      unsigned long top,
                                      unsigned long pitch,
                                      unsigned long destHeight,
                                      void *pixels,
                                      unsigned long flags) {
    auto *m = static_cast<DrSmackerHandle *>(movieVoid);
    if (!m) {
        return 0;
    }
    m->destX = static_cast<uint32_t>(left);
    m->destY = static_cast<uint32_t>(top);
    m->destPitch = static_cast<uint32_t>(pitch);
    m->destHeight = static_cast<uint32_t>(destHeight);
    m->destPixels = static_cast<uint8_t *>(pixels);
    m->copyFlags = static_cast<uint32_t>(flags);
    // In 16-bit centered movie mode (flags != 0), src/redsmk_copy_centered_16bit_frame.cpp
    // reads 32-bit DrSmackerHeader::width/height as LP64 unsigned long, causing left/top to wrap.
    // Recompute centered coordinates safely from the true header dimensions and clear the frame.
    if (flags != 0 && m->destPixels && m->destPitch >= m->hdr.width && m->destHeight >= m->hdr.height) {
        m->destX = (m->destPitch - m->hdr.width) / 2;
        m->destY = (m->destHeight - m->hdr.height) / 2;
        std::memset(m->destPixels, 0, static_cast<size_t>(m->destPitch) * m->destHeight);
    }
    return 1;
}

extern "C" void dr_sdl_video_set_rgb_palette(const uint8_t *rgb768);

unsigned long dr_smack_do_frame(void *movieVoid) {
    auto *m = static_cast<DrSmackerHandle *>(movieVoid);
    if (!m || !m->handle) {
        return 0;
    }

    if (m->copyFlags != 0) {
        // 16-bit movie path (320x240 centered) does not call Redwin_ApplyScaledPalette;
        // always upload the current frame's palette (synced by dr_smack_open/dr_smack_next_frame)
        // so scene palette changes render with exact colors.
        const unsigned char *pal = smk_get_palette(m->handle);
        if (pal) {
            std::memcpy(m->hdr.palette, pal, 768);
        }
        dr_sdl_video_set_rgb_palette(m->hdr.palette);
    }

    const unsigned char *src = smk_get_video(m->handle);
    if (src && m->destPixels && m->destPitch > 0 && m->destHeight > 0) {
        uint32_t srcW = m->hdr.width;
        uint32_t srcH = m->hdr.height;
        if (m->destX < m->destPitch && m->destY < m->destHeight) {
            uint32_t copyW = srcW;
            if (m->destX + copyW > m->destPitch) {
                copyW = m->destPitch - m->destX;
            }
            uint32_t copyH = srcH;
            if (m->destY + copyH > m->destHeight) {
                copyH = m->destHeight - m->destY;
            }
            for (uint32_t row = 0; row < copyH; ++row) {
                uint8_t *dstRow = m->destPixels + static_cast<size_t>(m->destY + row) * m->destPitch + m->destX;
                const uint8_t *srcRow = src + static_cast<size_t>(row) * srcW;
                std::memcpy(dstRow, srcRow, copyW);
            }
        }
    }

    pushFrameAudio(m);
    m->lastFrameNs = SDL_GetTicksNS();
    g_smkFramesDecoded.fetch_add(1, std::memory_order_relaxed);
    return 0;
}

void dr_smack_next_frame(void *movieVoid) {
    auto *m = static_cast<DrSmackerHandle *>(movieVoid);
    if (!m || !m->handle) {
        return;
    }
    char rc = smk_next(m->handle);
    if (rc == SMK_MORE || rc == SMK_LAST) {
        unsigned long curFrame = 0;
        smk_info_all(m->handle, &curFrame, nullptr, nullptr);
        m->hdr.frameNum = static_cast<uint32_t>(curFrame);
        syncPaletteFromLibsmacker(m, false);
        if (rc == SMK_LAST) {
            m->atEnd = true;
        }
    } else {
        m->atEnd = true;
        if (m->hdr.frames > 0) {
            m->hdr.frameNum = m->hdr.frames - 1;
        }
    }
}

void dr_smack_goto(void *movieVoid, unsigned long frame) {
    auto *m = static_cast<DrSmackerHandle *>(movieVoid);
    if (!m || !m->handle) {
        return;
    }
    m->atEnd = false;
    // RAD Smacker SmackGoto is 1-based (1 == first frame).
    if (frame <= 1) {
        smk_first(m->handle);
        m->hdr.frameNum = 0;
    } else {
        unsigned long target = frame - 1;
        if (target >= m->hdr.frames) {
            target = m->hdr.frames - 1;
        }
        smk_seek_keyframe(m->handle, target);
        unsigned long curFrame = 0;
        smk_info_all(m->handle, &curFrame, nullptr, nullptr);
        m->hdr.frameNum = static_cast<uint32_t>(curFrame);
    }
    syncPaletteFromLibsmacker(m, true);
}

extern "C" void dr_platform_poll_events(void);

unsigned long dr_smack_wait(void *movieVoid) {
    auto *m = static_cast<DrSmackerHandle *>(movieVoid);
    if (!m || !m->handle) {
        return 0;
    }
    if (isHeadlessTimingMode()) {
        return 0;
    }
    uint64_t nowNs = SDL_GetTicksNS();
    uint64_t framePeriodNs = static_cast<uint64_t>(m->usPerFrame * 1000.0);
    if (nowNs - m->lastFrameNs < framePeriodNs) {
        dr_platform_poll_events();
        SDL_Delay(1);
        return 1;
    }
    return 0;
}

void dr_smack_close(void *movieVoid) {
    auto *m = static_cast<DrSmackerHandle *>(movieVoid);
    if (!m) {
        return;
    }
    if (m->audioStream) {
        SDL_PauseAudioStreamDevice(m->audioStream);
        SDL_ClearAudioStream(m->audioStream);
        SDL_DestroyAudioStream(m->audioStream);
        m->audioStream = nullptr;
    }
    if (m->handle) {
        smk_close(m->handle);
        m->handle = nullptr;
    }
    delete m;
}

uint32_t dr_sdl_smacker_get_opens(void) {
    return g_smkOpens.load(std::memory_order_relaxed);
}
uint32_t dr_sdl_smacker_get_frames_decoded(void) {
    return g_smkFramesDecoded.load(std::memory_order_relaxed);
}
uint64_t dr_sdl_smacker_get_audio_bytes(void) {
    return g_smkAudioBytes.load(std::memory_order_relaxed);
}
void dr_sdl_smacker_reset_stats(void) {
    g_smkOpens.store(0, std::memory_order_relaxed);
    g_smkFramesDecoded.store(0, std::memory_order_relaxed);
    g_smkAudioBytes.store(0, std::memory_order_relaxed);
}

// 7 Smacker DLL IAT function pointers (smackw32.DLL ordinals 14/18/19/21/23/27/32)
extern void *(*const g_smackerOpen)(const char *, unsigned long, long) = dr_smack_open;
extern unsigned long (*const g_smackerCopyToBuffer)(void *, unsigned long, unsigned long, unsigned long, unsigned long, void *, unsigned long) = dr_smack_copy_to_buffer;
extern unsigned long (*const g_smackerDoFrame)(void *) = dr_smack_do_frame;
extern void (*const g_smackerNextFrame)(void *) = dr_smack_next_frame;
extern void (*const g_smackerGoto)(void *, unsigned long) = dr_smack_goto;
extern unsigned long (*const g_smackerWait)(void *) = dr_smack_wait;
extern void (*const g_smackerClose)(void *) = dr_smack_close;

} // extern "C"

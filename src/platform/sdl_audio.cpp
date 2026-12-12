#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "sdl_audio.h"
#include "vfs.h"

#include <SDL3/SDL.h>
#include <vorbis/vorbisfile.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace {

constexpr int kOutputRate = 44100;
constexpr int kOutputChannels = 2;
constexpr int kMaxSamples = 32;

// Miles sample status constants
constexpr uint32_t kSmpFree = 1;
constexpr uint32_t kSmpDone = 2;
constexpr uint32_t kSmpPlaying = 4;
constexpr uint32_t kSmpStopped = 8;

// Miles Redbook status constants (confirmed by src/sound_cd_update.cpp)
constexpr uint32_t kRedbookPlaying = 1;
constexpr uint32_t kRedbookStopped = 3;

struct SampleChannel {
    bool allocated = false;
    uint32_t status = kSmpDone;
    int volume = 127;    // 0..127
    int pan = 64;        // 0=left, 64=center, 127=right
    int loopCount = 1;   // 0=infinite, 1=once, N=N times
    int loopsDone = 0;

    // Decoded PCM (normalized to stereo or mono float in [-1, 1] at native sample rate)
    std::vector<int16_t> pcm;
    int channels = 1;
    int sampleRate = 22050;
    double playPos = 0.0; // in source frames
};

struct RedbookTrackInfo {
    uint32_t trackNumber = 0;
    std::string path;
    uint32_t startMs = 0;
    uint32_t endMs = 0;
    uint32_t durationMs = 0;
};

struct RedbookState {
    bool open = false;
    uint32_t status = kRedbookStopped;
    uint32_t currentTrack = 0;
    uint32_t playStartMs = 0;
    uint32_t playEndMs = 0;
    int volume = 127; // 0..127
    std::vector<RedbookTrackInfo> tracks;

    OggVorbis_File vf = {};
    bool vfOpen = false;
    int oggRate = 44100;
    int oggChannels = 2;
    std::vector<int16_t> oggBuf;
    size_t oggBufFrames = 0;
    double oggPos = 0.0;
    double decodedMs = 0.0;
};

struct SdlAudioState {
    std::mutex mtx;
    bool started = false;
    bool sdlAudioInit = false;
    bool driverOpen = false;
    bool shuttingDown = false;
    float fadeGain = 1.0f;
    SDL_AudioStream *stream = nullptr;

    int masterVolume = 127; // 0..127
    int driverToken = 1;
    int redbookToken = 1;
    std::string lastError;

    SampleChannel channels[kMaxSamples];
    RedbookState redbook;
    DrAudioStats stats = {};
};

SdlAudioState g_aud;

extern "C" uint32_t timeGetTime(void);

static uint16_t readLe16(const uint8_t *p) {
    return static_cast<uint16_t>(p[0] | (static_cast<uint16_t>(p[1]) << 8));
}

static uint32_t readLe32(const uint8_t *p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

static bool parseWavFromMemory(const uint8_t *data, SampleChannel &ch) {
    if (!data) return false;
    if (std::memcmp(data, "RIFF", 4) != 0 || std::memcmp(data + 8, "WAVE", 4) != 0) {
        return false;
    }
    uint32_t riffSize = readLe32(data + 4);
    size_t totalSize = static_cast<size_t>(riffSize) + 8;
    if (totalSize < 44 || totalSize > 64u * 1024u * 1024u) {
        return false;
    }

    uint16_t audioFormat = 0;
    uint16_t numChannels = 0;
    uint32_t sampleRate = 0;
    uint16_t bitsPerSample = 0;
    const uint8_t *pcmData = nullptr;
    uint32_t pcmBytes = 0;

    size_t pos = 12;
    while (pos + 8 <= totalSize) {
        const uint8_t *hdr = data + pos;
        uint32_t chunkSize = readLe32(hdr + 4);
        pos += 8;
        if (pos + chunkSize > totalSize) {
            chunkSize = static_cast<uint32_t>(totalSize - pos);
        }
        if (std::memcmp(hdr, "fmt ", 4) == 0 && chunkSize >= 16) {
            audioFormat = readLe16(data + pos + 0);
            numChannels = readLe16(data + pos + 2);
            sampleRate = readLe32(data + pos + 4);
            bitsPerSample = readLe16(data + pos + 14);
        } else if (std::memcmp(hdr, "data", 4) == 0) {
            pcmData = data + pos;
            pcmBytes = chunkSize;
        }
        pos += chunkSize + (chunkSize & 1u);
    }

    if (audioFormat != 1 || !pcmData || pcmBytes == 0) return false;
    if (numChannels != 1 && numChannels != 2) return false;
    if (bitsPerSample != 8 && bitsPerSample != 16) return false;
    if (sampleRate < 4000 || sampleRate > 192000) return false;

    ch.channels = numChannels;
    ch.sampleRate = static_cast<int>(sampleRate);
    if (bitsPerSample == 8) {
        ch.pcm.resize(pcmBytes);
        for (uint32_t i = 0; i < pcmBytes; ++i) {
            int s = (static_cast<int>(pcmData[i]) - 128) << 8;
            ch.pcm[i] = static_cast<int16_t>(s);
        }
    } else {
        uint32_t samples = pcmBytes / 2;
        ch.pcm.resize(samples);
        for (uint32_t i = 0; i < samples; ++i) {
            ch.pcm[i] = static_cast<int16_t>(readLe16(pcmData + i * 2));
        }
    }
    ch.playPos = 0.0;
    ch.loopsDone = 0;
    return !ch.pcm.empty();
}

static void closeRedbookStreamLocked() {
    if (g_aud.redbook.vfOpen) {
        ov_clear(&g_aud.redbook.vf);
        g_aud.redbook.vfOpen = false;
    }
    g_aud.redbook.oggBuf.clear();
    g_aud.redbook.oggBufFrames = 0;
    g_aud.redbook.oggPos = 0.0;
}

static bool refillRedbookBufferLocked() {
    if (!g_aud.redbook.vfOpen) return false;
    constexpr int kChunkBytes = 8192;
    char tmp[kChunkBytes];
    int bitstream = 0;
    long n = ov_read(&g_aud.redbook.vf, tmp, kChunkBytes, 0, 2, 1, &bitstream);
    if (n <= 0) {
        closeRedbookStreamLocked();
        g_aud.redbook.status = kRedbookStopped;
        return false;
    }
    int ch = std::max(1, g_aud.redbook.oggChannels);
    size_t sampleCount = static_cast<size_t>(n) / sizeof(int16_t);
    g_aud.redbook.oggBuf.resize(sampleCount);
    std::memcpy(g_aud.redbook.oggBuf.data(), tmp, sampleCount * sizeof(int16_t));
    g_aud.redbook.oggBufFrames = sampleCount / static_cast<size_t>(ch);
    g_aud.redbook.oggPos = 0.0;
    return g_aud.redbook.oggBufFrames > 0;
}

static void mixFramesLocked(int16_t *outStereo, int numFrames) {
    if (!outStereo || numFrames <= 0) return;
    std::vector<float> acc(static_cast<size_t>(numFrames) * 2u, 0.0f);

    const float masterGain = std::clamp(g_aud.masterVolume, 0, 127) / 127.0f;

    // 1. Mix active digital SFX channels
    for (int c = 0; c < kMaxSamples; ++c) {
        SampleChannel &ch = g_aud.channels[c];
        if (!ch.allocated || ch.status != kSmpPlaying || ch.pcm.empty()) continue;

        const size_t totalFrames = ch.pcm.size() / static_cast<size_t>(ch.channels);
        if (totalFrames == 0) {
            ch.status = kSmpDone;
            continue;
        }

        const float vol = (std::clamp(ch.volume, 0, 127) / 127.0f) * masterGain;
        const float panNorm = std::clamp(ch.pan, 0, 127) / 127.0f; // 0=L, 0.5=C, 1=R
        const float leftGain = vol * std::min(1.0f, (1.0f - panNorm) * 2.0f);
        const float rightGain = vol * std::min(1.0f, panNorm * 2.0f);
        const double step = static_cast<double>(ch.sampleRate) / static_cast<double>(kOutputRate);

        for (int i = 0; i < numFrames; ++i) {
            size_t idx = static_cast<size_t>(ch.playPos);
            if (idx >= totalFrames) {
                ++ch.loopsDone;
                if (ch.loopCount == 0 || ch.loopsDone < ch.loopCount) {
                    ch.playPos = 0.0;
                    idx = 0;
                } else {
                    ch.status = kSmpDone;
                    break;
                }
            }
            float l, r;
            if (ch.channels == 2) {
                l = static_cast<float>(ch.pcm[idx * 2]) / 32768.0f;
                r = static_cast<float>(ch.pcm[idx * 2 + 1]) / 32768.0f;
            } else {
                float m = static_cast<float>(ch.pcm[idx]) / 32768.0f;
                l = r = m;
            }
            acc[static_cast<size_t>(i) * 2 + 0] += l * leftGain;
            acc[static_cast<size_t>(i) * 2 + 1] += r * rightGain;
            ch.playPos += step;
        }
    }

    // 2. Mix active Redbook OGG music stream
    if (g_aud.redbook.open && g_aud.redbook.status == kRedbookPlaying && g_aud.redbook.vfOpen) {
        const float cdGain = std::clamp(g_aud.redbook.volume, 0, 127) / 127.0f;
        const double step = static_cast<double>(g_aud.redbook.oggRate) / static_cast<double>(kOutputRate);
        const double msPerOutFrame = 1000.0 / static_cast<double>(kOutputRate);

        for (int i = 0; i < numFrames; ++i) {
            if (static_cast<size_t>(g_aud.redbook.oggPos) >= g_aud.redbook.oggBufFrames) {
                if (!refillRedbookBufferLocked()) break;
            }
            size_t idx = static_cast<size_t>(g_aud.redbook.oggPos);
            float l, r;
            if (g_aud.redbook.oggChannels == 2) {
                l = static_cast<float>(g_aud.redbook.oggBuf[idx * 2]) / 32768.0f;
                r = static_cast<float>(g_aud.redbook.oggBuf[idx * 2 + 1]) / 32768.0f;
            } else {
                float m = static_cast<float>(g_aud.redbook.oggBuf[idx]) / 32768.0f;
                l = r = m;
            }
            acc[static_cast<size_t>(i) * 2 + 0] += l * cdGain;
            acc[static_cast<size_t>(i) * 2 + 1] += r * cdGain;
            g_aud.redbook.oggPos += step;
            g_aud.redbook.decodedMs += msPerOutFrame;
            if (g_aud.redbook.playEndMs > g_aud.redbook.playStartMs &&
                g_aud.redbook.playStartMs + static_cast<uint32_t>(g_aud.redbook.decodedMs) >= g_aud.redbook.playEndMs) {
                closeRedbookStreamLocked();
                g_aud.redbook.status = kRedbookStopped;
                break;
            }
        }
    }

    for (int i = 0; i < numFrames; ++i) {
        float g = 1.0f;
        if (g_aud.shuttingDown) {
            g = g_aud.fadeGain;
            g_aud.fadeGain = std::max(0.0f, g_aud.fadeGain - (1.0f / 1024.0f));
        }
        float vl = std::clamp(acc[static_cast<size_t>(i) * 2 + 0] * g, -1.0f, 1.0f);
        float vr = std::clamp(acc[static_cast<size_t>(i) * 2 + 1] * g, -1.0f, 1.0f);
        outStereo[static_cast<size_t>(i) * 2 + 0] = static_cast<int16_t>(vl * 32767.0f);
        outStereo[static_cast<size_t>(i) * 2 + 1] = static_cast<int16_t>(vr * 32767.0f);
    }
    g_aud.stats.framesMixed += static_cast<unsigned>(numFrames);
}

static void SDLCALL sdlAudioCallback(void * /*userdata*/, SDL_AudioStream *stream,
                                     int additionalAmount, int /*totalAmount*/) {
    if (additionalAmount <= 0) return;
    int numFrames = additionalAmount / static_cast<int>(sizeof(int16_t) * kOutputChannels);
    if (numFrames <= 0) return;
    if (numFrames > 4096) numFrames = 4096;

    std::vector<int16_t> buf(static_cast<size_t>(numFrames) * kOutputChannels);
    {
        std::lock_guard<std::mutex> lock(g_aud.mtx);
        mixFramesLocked(buf.data(), numFrames);
    }
    SDL_PutAudioStreamData(stream, buf.data(),
                           static_cast<int>(buf.size() * sizeof(int16_t)));
}

static void ensureSdlAudioStreamLocked() {
    if (g_aud.stream) return;
    if (!g_aud.sdlAudioInit) {
        if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
            g_aud.lastError = SDL_GetError();
            std::fprintf(stderr, "[sdl-audio] SDL_InitSubSystem(AUDIO) failed: %s\n", g_aud.lastError.c_str());
            return;
        }
        g_aud.sdlAudioInit = true;
    }
    SDL_AudioSpec spec{};
    spec.format = SDL_AUDIO_S16;
    spec.channels = kOutputChannels;
    spec.freq = kOutputRate;
    g_aud.stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec,
                                             sdlAudioCallback, nullptr);
    if (!g_aud.stream) {
        g_aud.lastError = SDL_GetError();
        std::fprintf(stderr, "[sdl-audio] SDL_OpenAudioDeviceStream failed: %s\n", g_aud.lastError.c_str());
        return;
    }
    SDL_ResumeAudioStreamDevice(g_aud.stream);
}

static SampleChannel *asSample(void *handle) {
    if (!handle) return nullptr;
    auto *ch = static_cast<SampleChannel *>(handle);
    if (ch < &g_aud.channels[0] || ch >= &g_aud.channels[kMaxSamples]) return nullptr;
    return ch;
}

}  // namespace

extern "C" {

void dr_sdl_audio_mix_frames(int16_t *outStereo, int numFrames) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    mixFramesLocked(outStereo, numFrames);
}

void dr_sdl_audio_get_stats(DrAudioStats *outStats) {
    if (!outStats) return;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    *outStats = g_aud.stats;
}

int AIL_startup(void) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    g_aud.started = true;
    g_aud.masterVolume = 127;
    return 1;
}

void AIL_shutdown(void) {
    bool hadStream = false;
    {
        std::lock_guard<std::mutex> lock(g_aud.mtx);
        if (g_aud.stream) {
            g_aud.shuttingDown = true;
            hadStream = true;
        }
    }
    const char *drv = std::getenv("SDL_AUDIODRIVER");
    bool isDummy = (drv && std::strcmp(drv, "dummy") == 0);
    if (hadStream && !isDummy) {
        // Let CoreAudio smoothly ramp the mixed output to zero (~23ms) + flush silence
        // so tearing down the audio device produces no DC-step pop.
        SDL_Delay(50);
    }
    SDL_AudioStream *streamToDestroy = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_aud.mtx);
        streamToDestroy = g_aud.stream;
        g_aud.stream = nullptr;
    }
    if (streamToDestroy) {
        SDL_PauseAudioStreamDevice(streamToDestroy);
        SDL_ClearAudioStream(streamToDestroy);
        SDL_DestroyAudioStream(streamToDestroy);
    }
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    g_aud.shuttingDown = false;
    g_aud.fadeGain = 1.0f;
    closeRedbookStreamLocked();
    g_aud.redbook.open = false;
    g_aud.redbook.tracks.clear();
    for (int i = 0; i < kMaxSamples; ++i) {
        g_aud.channels[i] = SampleChannel{};
    }
    g_aud.driverOpen = false;
    if (g_aud.sdlAudioInit) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        g_aud.sdlAudioInit = false;
    }
    g_aud.started = false;
}

int AIL_set_preference(uint32_t, int) { return 0; }

const char *AIL_last_error(void) {
    return g_aud.lastError.c_str();
}

int AIL_waveOutOpen(void **outDriver, void *, int, void *) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    ensureSdlAudioStreamLocked();
    g_aud.driverOpen = true;
    if (outDriver) *outDriver = &g_aud.driverToken;
    return 0; // 0 = success in Miles
}

void AIL_waveOutClose(void *) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    for (int i = 0; i < kMaxSamples; ++i) {
        g_aud.channels[i].status = kSmpDone;
        g_aud.channels[i].allocated = false;
        g_aud.channels[i].pcm.clear();
    }
    g_aud.driverOpen = false;
}

void AIL_digital_configuration(void *, int *rate, int *fmt, char *desc) {
    if (rate) *rate = kOutputRate;
    if (fmt) *fmt = 0;
    if (desc) std::snprintf(desc, 64, "SDL3 Audio");
}

int AIL_digital_master_volume(void *) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    return g_aud.masterVolume;
}

void AIL_set_digital_master_volume(void *, int vol) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    g_aud.masterVolume = std::clamp(vol, 0, 127);
}

void *AIL_allocate_sample_handle(void *) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    for (int i = 0; i < kMaxSamples; ++i) {
        if (!g_aud.channels[i].allocated) {
            g_aud.channels[i] = SampleChannel{};
            g_aud.channels[i].allocated = true;
            g_aud.channels[i].status = kSmpDone;
            return &g_aud.channels[i];
        }
    }
    return nullptr;
}

void AIL_release_sample_handle(void *handle) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    SampleChannel *ch = asSample(handle);
    if (!ch) return;
    ch->allocated = false;
    ch->status = kSmpDone;
    ch->pcm.clear();
}

void AIL_init_sample(void *handle) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    SampleChannel *ch = asSample(handle);
    if (!ch) return;
    ch->status = kSmpDone;
    ch->volume = 127;
    ch->pan = 64;
    ch->loopCount = 1;
    ch->loopsDone = 0;
    ch->playPos = 0.0;
}

int AIL_set_sample_file(void *handle, const void *fileImage, int /*block*/) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    SampleChannel *ch = asSample(handle);
    if (!ch || !fileImage) return 0;
    ch->status = kSmpDone;
    if (!parseWavFromMemory(static_cast<const uint8_t *>(fileImage), *ch)) {
        return 0;
    }
    ++g_aud.stats.samplesLoaded;
    return 1;
}

void AIL_set_sample_loop_count(void *handle, int loopCount) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    SampleChannel *ch = asSample(handle);
    if (!ch) return;
    ch->loopCount = loopCount;
}

void AIL_set_sample_pan(void *handle, int pan) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    SampleChannel *ch = asSample(handle);
    if (!ch) return;
    ch->pan = std::clamp(pan, 0, 127);
}

void AIL_set_sample_volume(void *handle, int volume) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    SampleChannel *ch = asSample(handle);
    if (!ch) return;
    ch->volume = std::clamp(volume, 0, 127);
}

static bool audioTraceEnabled() {
    static int cached = -1;
    if (cached < 0) {
        const char *env = std::getenv("DR_AUDIO_TRACE");
        cached = (env && env[0] && env[0] != '0') ? 1 : 0;
    }
    return cached == 1;
}

void AIL_start_sample(void *handle) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    SampleChannel *ch = asSample(handle);
    if (!ch || ch->pcm.empty()) return;
    ch->playPos = 0.0;
    ch->loopsDone = 0;
    ch->status = kSmpPlaying;
    ++g_aud.stats.samplesStarted;
    if (audioTraceEnabled()) {
        int idx = static_cast<int>(ch - &g_aud.channels[0]);
        std::fprintf(stderr, "[audio-trace] START ch=%d vol=%d pan=%d loop=%d rate=%d chs=%d frames=%zu\n",
                     idx, ch->volume, ch->pan, ch->loopCount, ch->sampleRate, ch->channels,
                     ch->pcm.size() / static_cast<size_t>(std::max(1, ch->channels)));
    }
}

void AIL_end_sample(void *handle) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    SampleChannel *ch = asSample(handle);
    if (!ch) return;
    if (audioTraceEnabled() && ch->status == kSmpPlaying) {
        int idx = static_cast<int>(ch - &g_aud.channels[0]);
        std::fprintf(stderr, "[audio-trace] END ch=%d loop=%d\n", idx, ch->loopCount);
    }
    ch->status = kSmpDone;
}

uint32_t AIL_sample_status(void *handle) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    SampleChannel *ch = asSample(handle);
    if (!ch) return kSmpDone;
    return ch->status;
}

void *AIL_mem_alloc_lock(uint32_t sz) {
    return std::calloc(1, sz ? sz : 1);
}

void AIL_mem_free_lock(void *p) {
    std::free(p);
}

uint32_t AIL_ms_count(void) {
    return timeGetTime();
}

// =========================================================================
// Redbook CD Audio backed by GOG music/Track02.ogg..TrackNN.ogg + libvorbisfile
// =========================================================================
void *AIL_redbook_open(int /*which*/) {
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    ensureSdlAudioStreamLocked();
    closeRedbookStreamLocked();
    g_aud.redbook.tracks.clear();

    // Virtual Track 1 = CD-ROM data track (0..1000ms)
    RedbookTrackInfo dataTrack;
    dataTrack.trackNumber = 1;
    dataTrack.startMs = 0;
    dataTrack.endMs = 1000;
    dataTrack.durationMs = 1000;
    g_aud.redbook.tracks.push_back(dataTrack);

    uint32_t cursorMs = 1000;
    unsigned audioFound = 0;
    for (uint32_t t = 2; t <= 99; ++t) {
        char rel[64];
        std::snprintf(rel, sizeof(rel), "music/Track%02u.ogg", t);
        std::string resolved = dr_vfs_resolve_read(rel);
        OggVorbis_File probe{};
        if (ov_fopen(resolved.c_str(), &probe) == 0) {
            double sec = ov_time_total(&probe, -1);
            ov_clear(&probe);
            uint32_t durMs = (sec > 0.0) ? static_cast<uint32_t>(sec * 1000.0) : 60000u;
            RedbookTrackInfo ti;
            // Expose a contiguous virtual CD when the supplied files skip a number.
            ti.trackNumber = audioFound + 2;
            ti.path = resolved;
            ti.startMs = cursorMs;
            ti.endMs = cursorMs + durMs;
            ti.durationMs = durMs;
            cursorMs = ti.endMs;
            g_aud.redbook.tracks.push_back(ti);
            ++audioFound;
        }
    }

    if (audioFound == 0) {
        g_aud.redbook.open = false;
        return nullptr;
    }

    g_aud.redbook.open = true;
    g_aud.redbook.status = kRedbookStopped;
    g_aud.redbook.currentTrack = 0;
    g_aud.redbook.volume = 127;
    g_aud.stats.redbookTracksFound = audioFound;
    std::fprintf(stderr, "[sdl-audio] Redbook opened: %u OGG tracks (virtual CD 2..%u)\n",
                 audioFound, static_cast<unsigned>(g_aud.redbook.tracks.back().trackNumber));
    return &g_aud.redbookToken;
}

void AIL_redbook_close(void *redbook) {
    if (!redbook) return;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    closeRedbookStreamLocked();
    g_aud.redbook.open = false;
    g_aud.redbook.status = kRedbookStopped;
    g_aud.redbook.tracks.clear();
}

uint32_t AIL_redbook_tracks(void *redbook) {
    if (!redbook) return 0;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    if (!g_aud.redbook.open) return 0;
    return static_cast<uint32_t>(g_aud.redbook.tracks.size());
}

uint32_t AIL_redbook_track(void *redbook) {
    if (!redbook) return 0;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    return g_aud.redbook.currentTrack;
}

void AIL_redbook_track_info(void *redbook, uint32_t track, uint32_t *startOut, uint32_t *endOut) {
    if (startOut) *startOut = 0;
    if (endOut) *endOut = 0;
    if (!redbook) return;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    for (const auto &ti : g_aud.redbook.tracks) {
        if (ti.trackNumber == track) {
            if (startOut) *startOut = ti.startMs;
            if (endOut) *endOut = ti.endMs;
            return;
        }
    }
}

uint32_t AIL_redbook_play(void *redbook, uint32_t startMs, uint32_t endMs) {
    if (!redbook) return kRedbookStopped;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    if (!g_aud.redbook.open) return kRedbookStopped;
    closeRedbookStreamLocked();

    const RedbookTrackInfo *target = nullptr;
    for (const auto &ti : g_aud.redbook.tracks) {
        if (!ti.path.empty() && startMs >= ti.startMs && startMs < ti.endMs) {
            target = &ti;
            break;
        }
    }
    if (!target) {
        g_aud.redbook.status = kRedbookStopped;
        return kRedbookStopped;
    }

    if (ov_fopen(target->path.c_str(), &g_aud.redbook.vf) != 0) {
        g_aud.redbook.status = kRedbookStopped;
        return kRedbookStopped;
    }

    vorbis_info *vi = ov_info(&g_aud.redbook.vf, -1);
    g_aud.redbook.oggRate = (vi && vi->rate > 0) ? static_cast<int>(vi->rate) : kOutputRate;
    g_aud.redbook.oggChannels = (vi && vi->channels > 0) ? vi->channels : 2;
    g_aud.redbook.vfOpen = true;

    double seekSec = static_cast<double>(startMs - target->startMs) / 1000.0;
    if (seekSec > 0.0) {
        ov_time_seek(&g_aud.redbook.vf, seekSec);
    }

    g_aud.redbook.currentTrack = target->trackNumber;
    g_aud.redbook.playStartMs = startMs;
    g_aud.redbook.playEndMs = endMs > startMs ? endMs : target->endMs;
    g_aud.redbook.decodedMs = 0.0;
    g_aud.redbook.status = kRedbookPlaying;
    ++g_aud.stats.redbookPlays;
    if (audioTraceEnabled()) {
        std::fprintf(stderr, "[audio-trace] REDBOOK_PLAY track=%u (%u..%u ms)\n",
                     target->trackNumber, g_aud.redbook.playStartMs, g_aud.redbook.playEndMs);
    }
    return kRedbookPlaying;
}

uint32_t AIL_redbook_stop(void *redbook) {
    if (!redbook) return kRedbookStopped;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    if (audioTraceEnabled() && g_aud.redbook.status == kRedbookPlaying) {
        std::fprintf(stderr, "[audio-trace] REDBOOK_STOP track=%u\n", g_aud.redbook.currentTrack);
    }
    closeRedbookStreamLocked();
    g_aud.redbook.status = kRedbookStopped;
    return kRedbookStopped;
}

uint32_t AIL_redbook_status(void *redbook) {
    if (!redbook) return kRedbookStopped;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    return g_aud.redbook.status;
}

uint32_t AIL_redbook_position(void *redbook) {
    if (!redbook) return 0;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    if (!g_aud.redbook.open || g_aud.redbook.status != kRedbookPlaying) return 0;
    return g_aud.redbook.playStartMs + static_cast<uint32_t>(g_aud.redbook.decodedMs);
}

int AIL_redbook_volume(void *redbook) {
    if (!redbook) return 0;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    return g_aud.redbook.volume;
}

int AIL_redbook_set_volume(void *redbook, int vol) {
    if (!redbook) return 0;
    std::lock_guard<std::mutex> lock(g_aud.mtx);
    int prev = g_aud.redbook.volume;
    g_aud.redbook.volume = std::clamp(vol, 0, 127);
    return prev;
}

int SmackSoundUseDriver(void *) { return 0; }

}  // extern "C"

// Unit tests for Phase 3 SDL3 + libvorbisfile Miles Sound System backend (port/sdl_audio.cpp).
#include <SDL3/SDL.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/stat.h>
#include <vector>

#include "sdl_audio.h"
#include "vfs.h"
#include "temp_dir.h"

extern "C" {
unsigned timeGetTime(void) {
    return static_cast<unsigned>(SDL_GetTicks()) + 1000u;
}
int AIL_startup(void);
void AIL_shutdown(void);
int AIL_waveOutOpen(void **driver, void *hwnd, int deviceId, const void *wfx);
void AIL_waveOutClose(void *driver);
void AIL_digital_configuration(void *driver, int *rate, int *format, char *name);
int AIL_digital_master_volume(void *driver);
void AIL_set_digital_master_volume(void *driver, int volume);
void *AIL_allocate_sample_handle(void *driver);
void AIL_release_sample_handle(void *sample);
void AIL_init_sample(void *sample);
int AIL_set_sample_file(void *sample, const void *fileImage, int block);
void AIL_set_sample_volume(void *sample, int volume);
void AIL_set_sample_pan(void *sample, int pan);
void AIL_set_sample_loop_count(void *sample, int loopCount);
void AIL_start_sample(void *sample);
void AIL_end_sample(void *sample);
int AIL_sample_status(void *sample);

void *AIL_redbook_open(int drive);
void AIL_redbook_close(void *rb);
int AIL_redbook_tracks(void *rb);
int AIL_redbook_track(void *rb);
void AIL_redbook_track_info(void *rb, int track, unsigned *startMs, unsigned *endMs);
int AIL_redbook_play(void *rb, unsigned startMs, unsigned endMs);
int AIL_redbook_stop(void *rb);
int AIL_redbook_status(void *rb);
unsigned AIL_redbook_position(void *rb);
int AIL_redbook_volume(void *rb);
void AIL_redbook_set_volume(void *rb, int volume);
}

static int g_failures = 0;

#define CHECK(cond, msg)                                                      \
    do {                                                                      \
        if (!(cond)) {                                                        \
            std::fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__,    \
                         (msg));                                              \
            ++g_failures;                                                     \
        }                                                                     \
    } while (0)

static void appendU16(std::vector<uint8_t> &buf, uint16_t v) {
    buf.push_back(static_cast<uint8_t>(v & 0xFF));
    buf.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
}

static void appendU32(std::vector<uint8_t> &buf, uint32_t v) {
    buf.push_back(static_cast<uint8_t>(v & 0xFF));
    buf.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
    buf.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
    buf.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
}

static std::vector<uint8_t> makeWav16Mono(uint32_t sampleRate, uint32_t numFrames,
                                          int16_t amplitude) {
    uint32_t dataBytes = numFrames * 2u;
    std::vector<uint8_t> wav;
    wav.reserve(44 + dataBytes);
    wav.insert(wav.end(), {'R', 'I', 'F', 'F'});
    appendU32(wav, 36u + dataBytes);
    wav.insert(wav.end(), {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '});
    appendU32(wav, 16u);
    appendU16(wav, 1u); // PCM
    appendU16(wav, 1u); // mono
    appendU32(wav, sampleRate);
    appendU32(wav, sampleRate * 2u);
    appendU16(wav, 2u);
    appendU16(wav, 16u);
    wav.insert(wav.end(), {'d', 'a', 't', 'a'});
    appendU32(wav, dataBytes);
    for (uint32_t i = 0; i < numFrames; ++i) {
        double phase = 2.0 * 3.14159265358979323846 * 440.0 * static_cast<double>(i) /
                       static_cast<double>(sampleRate);
        int16_t s = static_cast<int16_t>(std::sin(phase) * static_cast<double>(amplitude));
        appendU16(wav, static_cast<uint16_t>(s));
    }
    return wav;
}

static std::vector<uint8_t> makeWav8Stereo(uint32_t sampleRate, uint32_t numFrames) {
    uint32_t dataBytes = numFrames * 2u;
    std::vector<uint8_t> wav;
    wav.reserve(44 + dataBytes);
    wav.insert(wav.end(), {'R', 'I', 'F', 'F'});
    appendU32(wav, 36u + dataBytes);
    wav.insert(wav.end(), {'W', 'A', 'V', 'E', 'f', 'm', 't', ' '});
    appendU32(wav, 16u);
    appendU16(wav, 1u); // PCM
    appendU16(wav, 2u); // stereo
    appendU32(wav, sampleRate);
    appendU32(wav, sampleRate * 2u);
    appendU16(wav, 2u);
    appendU16(wav, 8u);
    wav.insert(wav.end(), {'d', 'a', 't', 'a'});
    appendU32(wav, dataBytes);
    for (uint32_t i = 0; i < numFrames; ++i) {
        uint8_t l = (i & 16) ? 220u : 36u;
        uint8_t r = (i & 16) ? 180u : 76u;
        wav.push_back(l);
        wav.push_back(r);
    }
    return wav;
}

static void testDigitalWavMixing() {
    CHECK(AIL_startup() == 1, "AIL_startup returns 1");

    void *driver = nullptr;
    CHECK(AIL_waveOutOpen(&driver, nullptr, 0, nullptr) == 0, "AIL_waveOutOpen returns 0");
    CHECK(driver != nullptr, "driver handle non-null");

    int rate = 0, fmt = 0;
    char name[128] = {0};
    AIL_digital_configuration(driver, &rate, &fmt, name);
    CHECK(rate == 44100, "mixer rate is 44100 Hz");
    CHECK(name[0] != '\0', "driver name non-empty");

    AIL_set_digital_master_volume(driver, 127);
    CHECK(AIL_digital_master_volume(driver) == 127, "master volume roundtrip");

    void *smp = AIL_allocate_sample_handle(driver);
    CHECK(smp != nullptr, "allocate sample handle");
    AIL_init_sample(smp);

    // Reject corrupt WAV cleanly.
    const uint8_t garbage[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    CHECK(AIL_set_sample_file(smp, garbage, 0) == 0, "corrupt WAV rejected");

    // 16-bit mono 22050 Hz WAV with hard-left pan (pan=0).
    std::vector<uint8_t> wav16 = makeWav16Mono(22050, 2205, 24000);
    CHECK(AIL_set_sample_file(smp, wav16.data(), 0) == 1, "16-bit mono WAV accepted");
    AIL_set_sample_volume(smp, 127);
    AIL_set_sample_pan(smp, 0);
    AIL_set_sample_loop_count(smp, 1);
    AIL_start_sample(smp);
    CHECK(AIL_sample_status(smp) == 4, "sample status is SMP_PLAYING (4)");

    std::vector<int16_t> mix(1024 * 2, 0);
    dr_sdl_audio_mix_frames(mix.data(), 1024);
    int64_t leftEnergy = 0, rightEnergy = 0;
    for (int i = 0; i < 1024; ++i) {
        leftEnergy += std::abs(static_cast<int>(mix[i * 2 + 0]));
        rightEnergy += std::abs(static_cast<int>(mix[i * 2 + 1]));
    }
    CHECK(leftEnergy > 100000, "hard-left pan produces strong left energy");
    CHECK(rightEnergy == 0, "hard-left pan produces zero right energy");

    // Switch to hard-right pan (pan=127) and mix next block.
    AIL_set_sample_pan(smp, 127);
    dr_sdl_audio_mix_frames(mix.data(), 1024);
    leftEnergy = 0;
    rightEnergy = 0;
    for (int i = 0; i < 1024; ++i) {
        leftEnergy += std::abs(static_cast<int>(mix[i * 2 + 0]));
        rightEnergy += std::abs(static_cast<int>(mix[i * 2 + 1]));
    }
    CHECK(leftEnergy == 0, "hard-right pan produces zero left energy");
    CHECK(rightEnergy > 100000, "hard-right pan produces strong right energy");

    // Drain remaining frames (~2205*2 = 4410 frames total) until SMP_DONE (2).
    for (int step = 0; step < 8; ++step) {
        dr_sdl_audio_mix_frames(mix.data(), 1024);
    }
    CHECK(AIL_sample_status(smp) == 2, "sample transitions to SMP_DONE (2)");

    // 8-bit stereo 44100 Hz WAV.
    AIL_init_sample(smp);
    std::vector<uint8_t> wav8 = makeWav8Stereo(44100, 1024);
    CHECK(AIL_set_sample_file(smp, wav8.data(), 0) == 1, "8-bit stereo WAV accepted");
    AIL_set_sample_volume(smp, 127);
    AIL_set_sample_pan(smp, 64);
    AIL_set_sample_loop_count(smp, 1);
    AIL_start_sample(smp);
    dr_sdl_audio_mix_frames(mix.data(), 512);
    leftEnergy = 0;
    rightEnergy = 0;
    for (int i = 0; i < 512; ++i) {
        leftEnergy += std::abs(static_cast<int>(mix[i * 2 + 0]));
        rightEnergy += std::abs(static_cast<int>(mix[i * 2 + 1]));
    }
    CHECK(leftEnergy > 100000 && rightEnergy > 50000, "8-bit stereo WAV mixes both channels");

    AIL_end_sample(smp);
    CHECK(AIL_sample_status(smp) == 2, "AIL_end_sample sets SMP_DONE");

    AIL_release_sample_handle(smp);
    AIL_waveOutClose(driver);
    AIL_shutdown();
}

static void testRedbookOggStreaming(const char *gogDir) {
    TempDir profile;
    struct stat st;
    if (stat(gogDir, &st) != 0 || !S_ISDIR(st.st_mode)) {
        std::printf("[test_sdl_audio] SKIP Redbook OGG test (%s not found)\n", gogDir);
        return;
    }

    dr_vfs_set_data_root(gogDir);
    dr_vfs_set_user_root(profile.path());
    CHECK(AIL_startup() == 1, "AIL_startup for redbook");
    void *driver = nullptr;
    CHECK(AIL_waveOutOpen(&driver, nullptr, 0, nullptr) == 0, "waveOutOpen for redbook");

    void *rb = AIL_redbook_open(0);
    CHECK(rb != nullptr, "AIL_redbook_open succeeded on GOG music/");
    if (rb) {
        int tracks = AIL_redbook_tracks(rb);
        CHECK(tracks >= 11, "GOG music has at least 11 tracks (1 data + 10 OGG)");

        unsigned startMs = 0, endMs = 0;
        AIL_redbook_track_info(rb, 2, &startMs, &endMs);
        CHECK(endMs > startMs + 10000, "Track 2 has valid duration > 10s");

        AIL_redbook_set_volume(rb, 127);
        CHECK(AIL_redbook_volume(rb) == 127, "Redbook volume roundtrip");

        CHECK(AIL_redbook_play(rb, startMs, endMs) == 1, "AIL_redbook_play returns REDBOOK_PLAYING (1)");
        CHECK(AIL_redbook_status(rb) == 1, "AIL_redbook_status is playing");
        CHECK(AIL_redbook_track(rb) == 2, "AIL_redbook_track reports track 2");

        // Mix several chunks (OGG tracks may start with brief silence, so sample ~1.5s).
        std::vector<int16_t> mix(4096 * 2, 0);
        int64_t totalEnergy = 0;
        for (int i = 0; i < 16; ++i) {
            dr_sdl_audio_mix_frames(mix.data(), 4096);
            for (int f = 0; f < 4096 * 2; ++f) {
                totalEnergy += std::abs(static_cast<int>(mix[f]));
            }
        }
        CHECK(totalEnergy > 100000, "Redbook OGG streaming produces non-zero decoded PCM");
        CHECK(AIL_redbook_position(rb) > startMs, "Redbook position advances during playback");

        AIL_redbook_stop(rb);
        CHECK(AIL_redbook_status(rb) == 3, "AIL_redbook_stop sets REDBOOK_STOPPED (3)");
        AIL_redbook_close(rb);
    }

    AIL_waveOutClose(driver);
    AIL_shutdown();
}

int main(int argc, char **argv) {
    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
    if (!SDL_Init(SDL_INIT_AUDIO)) {
        std::fprintf(stderr, "SDL_Init(SDL_INIT_AUDIO) failed: %s\n", SDL_GetError());
        return 1;
    }

    testDigitalWavMixing();
    if (argc == 2) testRedbookOggStreaming(argv[1]);

    SDL_Quit();

    if (g_failures == 0) {
        std::printf("[test_sdl_audio] PASS (WAV 8/16-bit mono/stereo mixing, pan/volume)\n");
        return 0;
    }
    std::fprintf(stderr, "[test_sdl_audio] FAILED (%d assertion(s))\n", g_failures);
    return 1;
}

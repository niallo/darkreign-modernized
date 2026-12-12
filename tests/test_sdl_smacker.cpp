#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "sdl_smacker.h"
#include "vfs.h"
#include "temp_dir.h"

#include <SDL3/SDL.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <vector>

static int testSmkFile(const char *relPath, bool expectAudio) {
    void *mVoid = dr_smack_open(relPath, 0xfe000UL, 0);
    if (!mVoid) {
        std::fprintf(stderr, "FAIL: dr_smack_open(%s) returned NULL\n", relPath);
        return 1;
    }
    auto *hdr = static_cast<DrSmackerHeader *>(mVoid);
    if (hdr->width == 0 || hdr->height == 0 || hdr->frames < 2) {
        std::fprintf(stderr, "FAIL: invalid dimensions/frames for %s (%ux%u, frames=%u)\n",
                     relPath, hdr->width, hdr->height, hdr->frames);
        dr_smack_close(mVoid);
        return 1;
    }

    // Check initial palette is non-all-zero
    int nonZeroPal = 0;
    for (int i = 0; i < 768; ++i) {
        if (hdr->palette[i] != 0) ++nonZeroPal;
    }
    if (nonZeroPal < 16 || hdr->newPalette == 0) {
        std::fprintf(stderr, "FAIL: invalid initial palette for %s (nonZero=%d, newPalette=%u)\n",
                     relPath, nonZeroPal, hdr->newPalette);
        dr_smack_close(mVoid);
        return 1;
    }

    std::vector<uint8_t> buf(static_cast<size_t>(hdr->width) * hdr->height, 0);
    dr_smack_copy_to_buffer(mVoid, 0, 0, hdr->width, hdr->height, buf.data(), 0);

    uint64_t audioBefore = dr_sdl_smacker_get_audio_bytes();
    uint32_t steps = hdr->frames < 8 ? hdr->frames : 8;
    std::set<uint8_t> distinctPixels;

    for (uint32_t i = 0; i < steps; ++i) {
        dr_smack_do_frame(mVoid);
        for (size_t p = 0; p < buf.size(); p += 13) {
            distinctPixels.insert(buf[p]);
        }
        if (dr_smack_wait(mVoid) != 0) {
            std::fprintf(stderr, "FAIL: dr_smack_wait returned non-zero in dummy mode\n");
            dr_smack_close(mVoid);
            return 1;
        }
        if (i + 1 < steps) {
            dr_smack_next_frame(mVoid);
            if (hdr->frameNum != i + 1) {
                std::fprintf(stderr, "FAIL: expected frameNum=%u got %u for %s\n",
                             i + 1, hdr->frameNum, relPath);
                dr_smack_close(mVoid);
                return 1;
            }
        }
    }

    if (distinctPixels.size() < 4) {
        std::fprintf(stderr, "FAIL: decoded pixels appear blank for %s (%zu distinct indices)\n",
                     relPath, distinctPixels.size());
        dr_smack_close(mVoid);
        return 1;
    }

    // Test SmackGoto(m, 1) loop rewind
    dr_smack_goto(mVoid, 1);
    if (hdr->frameNum != 0) {
        std::fprintf(stderr, "FAIL: dr_smack_goto(1) left frameNum=%u for %s\n",
                     hdr->frameNum, relPath);
        dr_smack_close(mVoid);
        return 1;
    }
    dr_smack_do_frame(mVoid);

    uint64_t audioDecoded = dr_sdl_smacker_get_audio_bytes() - audioBefore;
    if (expectAudio && audioDecoded == 0) {
        std::fprintf(stderr, "FAIL: expected audio bytes for %s but decoded 0\n", relPath);
        dr_smack_close(mVoid);
        return 1;
    }

    std::printf("PASS: %s (%ux%u, frames=%u, distinctPixels=%zu, palNonZero=%d, audioBytes=%llu)\n",
                relPath, hdr->width, hdr->height, hdr->frames,
                distinctPixels.size(), nonZeroPal,
                static_cast<unsigned long long>(audioDecoded));

    dr_smack_close(mVoid);
    return 0;
}

extern "C" int dr_sdl_video_is_headless(void) { return 1; }
extern "C" void dr_platform_poll_events(void) {}
extern "C" void dr_sdl_video_set_rgb_palette(const uint8_t *) {}

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    const char *dataDir = argv[1];
    TempDir profile;
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");

    if (!SDL_Init(SDL_INIT_AUDIO)) {
        std::fprintf(stderr, "WARN: SDL_Init(AUDIO) failed: %s\n", SDL_GetError());
    }

    dr_vfs_set_data_root(dataDir);
    dr_vfs_set_user_root(profile.path());
    dr_sdl_smacker_reset_stats();

    // Verify missing file returns NULL cleanly
    if (dr_smack_open("dark\\shell\\DOES_NOT_EXIST.SMK", 0, 0) != nullptr) {
        std::fprintf(stderr, "FAIL: missing .SMK should return NULL\n");
        return 1;
    }

    if (testSmkFile("dark\\shell\\BRIEF_F.SMK", false) != 0) {
        return 1;
    }
    if (testSmkFile("dark\\shell\\CUBE_IN.SMK", true) != 0) {
        return 1;
    }

    if (dr_sdl_smacker_get_opens() != 2 || dr_sdl_smacker_get_frames_decoded() < 16) {
        std::fprintf(stderr, "FAIL: unexpected stats opens=%u frames=%u\n",
                     dr_sdl_smacker_get_opens(), dr_sdl_smacker_get_frames_decoded());
        return 1;
    }

    SDL_Quit();
    return 0;
}

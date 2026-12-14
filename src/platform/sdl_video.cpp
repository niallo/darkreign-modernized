#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "sdl_video.h"
#include "battle_camera.h"
#include "presentation.h"
#include "sdl_input.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

struct PaletteEntryWin {
    uint8_t peRed;
    uint8_t peGreen;
    uint8_t peBlue;
    uint8_t peFlags;
};

struct SdlVideoState {
    bool initialized = false;
    bool headless = false;
    bool profileFrames = false;
    bool sdlInitialized = false;
    bool shouldQuit = false;
    bool backLocked = false;
    bool preparedThisFrame = false;
    bool fullscreen = false;
    bool startFullscreen = false;

    int width = 640;
    int height = 480;
    int depth = 8;
    int movieWidth = 0, movieHeight = 0;

    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *texture = nullptr;

    std::vector<uint8_t> backBuffer;
    std::vector<uint32_t> rgbaBuffer;
    display::WorldLayer world;
    // Low byte = sampled terrain, bit 8 = explicit UI coverage.
    Uint16 worldSample[BattleSize][BattleLayout::maximum - BattleLayout::dock];
    const unsigned char *cursor = nullptr;
    int cursorX = 0, cursorY = 0, cursorPitch = 0;
    int outputWidth() const { return width + battleLayout.extra(); }
    PaletteEntryWin unscaledPalette[256] = {};
    uint32_t paletteArgb[256] = {};
    bool paletteLoaded = false;

    unsigned flipCount = 0;
    uint64_t nextFlipNs = 0;
    unsigned screenshotFrame = 0;
    std::string screenshotOutPath;
    bool screenshotSaved = false;
};

SdlVideoState g_vid;
display::Presentation screen;
display::Settings settings, saved;
std::string configFile, pendingCapture, notice;
Uint64 noticeUntil = 0;
bool preview = false, forced = false, storedFullscreen = false;

extern "C" int dr_sdl_video_is_headless(void) {
    return g_vid.headless ? 1 : 0;
}

extern "C" {
extern signed char g_videoPaletteIntensity;
extern unsigned g_gameTick;
}

static uint8_t scalePaletteChannel(uint8_t ch) {
    int intensity = g_videoPaletteIntensity;
    if (intensity <= 0) intensity = 5;
    if (intensity > 9) intensity = 9;
    int v = (static_cast<int>(ch) * intensity) / 5;
    if (v < 0) v = 0;
    if (v > 255) v = 255;
    return static_cast<uint8_t>(v);
}

static void rebuildPaletteLut() {
    for (int i = 0; i < 256; ++i) {
        uint8_t r = scalePaletteChannel(g_vid.unscaledPalette[i].peRed);
        uint8_t g = scalePaletteChannel(g_vid.unscaledPalette[i].peGreen);
        uint8_t b = scalePaletteChannel(g_vid.unscaledPalette[i].peBlue);
        g_vid.paletteArgb[i] = 0xFF000000u | (static_cast<uint32_t>(r) << 16) |
                               (static_cast<uint32_t>(g) << 8) | static_cast<uint32_t>(b);
    }
}

static void ensureSdlWindowAndTexture(int width, int height, bool fullscreen);

static void convertBackBufferToRgba() {
    if (g_vid.renderer && g_vid.texture && g_vid.texture->w != g_vid.outputWidth())
        ensureSdlWindowAndTexture(g_vid.outputWidth(), g_vid.height, g_vid.fullscreen);
    const size_t n = static_cast<size_t>(g_vid.width) * static_cast<size_t>(g_vid.height);
    if (g_vid.backBuffer.size() < n || g_vid.rgbaBuffer.size() < n) return;
    const int width = g_vid.outputWidth();
    g_vid.rgbaBuffer.resize(size_t(width) * g_vid.height);
    const uint8_t *src = g_vid.backBuffer.data();
    uint32_t *dst = g_vid.rgbaBuffer.data();
    const uint32_t *lut = g_vid.paletteArgb;
    // The movie can use any colour for index zero. Leave a true black
    // matte outside its rectangle without modifying any palette entries.
    if (g_vid.movieWidth > 0 && g_vid.movieHeight > 0 && g_vid.movieWidth <= g_vid.width &&
        g_vid.movieHeight <= g_vid.height) {
        int left = (g_vid.width - g_vid.movieWidth) / 2;
        int top = (g_vid.height - g_vid.movieHeight) / 2;
        for (int y = 0; y < g_vid.height; ++y) {
            int i = y * g_vid.width;
            int end = i + g_vid.width;
            if (y >= top && y < top + g_vid.movieHeight) {
                std::fill(dst + i, dst + i + left, 0xff000000u);
                i += left;
                int right = i + g_vid.movieWidth;
                for (; i < right; ++i)
                    dst[i] = lut[src[i]];
            }
            std::fill(dst + i, dst + end, 0xff000000u);
        }
        return;
    }
    if (battleLayout.extra()) {
        for (int y = 0; y < g_vid.height; ++y) {
            auto *out = dst + y * width;
            const auto *row = src + y * g_vid.width;
            for (int x = 0; x < BattleSize; ++x) out[x] = lut[row[x]];
            // Repeat a four-pixel strip of bare metal beyond the last
            // top-bar button, preserving the original end caps.
            for (int x = BattleSize; x < BattleWidth(); ++x)
                out[x] = lut[y < 32 ? row[437 + x % 4] : battleOverlay[y][x]];
            for (int x = BattleSize; x < BattleLayout::classic; ++x) out[x + battleLayout.extra()] = lut[row[x]];
        }
    } else {
        for (size_t i = 0; i < n; ++i) dst[i] = lut[src[i]];
    }
    if (!g_vid.world.pixels) return;
    // Keep the logical screenshot and software fallback RGB intact. Only
    // the GPU uses alpha, to punch the battlefield out of the UI texture.
    for (int y = 0; y < BattleSize; ++y) {
        int row = (32 + y) * g_vid.width;
        for (int x = 0; x < BattleWidth(); ++x) {
            auto &sample = g_vid.worldSample[y][x];
            if ((x < BattleSize ? src[row + x] : battleOverlay[y + 32][x]) == sample)
                dst[(32 + y) * width + x] &= 0x00ffffffu;
            // A subsequent present can move the cursor over a paused frame.
            sample &= 255;
        }
    }
    if (g_vid.cursor) {
        for (int y = 0; y < 32; ++y) {
            int sy = y + g_vid.cursorY;
            if (sy < 0 || sy >= g_vid.height) continue;
            for (int x = 0; x < 32; ++x) {
                int sx = x + g_vid.cursorX;
                auto index = g_vid.cursor[y * g_vid.cursorPitch + x];
                if (index && sx >= 0 && sx < width) dst[sy * width + sx] = lut[index];
            }
        }
        g_vid.cursor = nullptr;
    }
}

// =========================================================================
// Self-contained uncompressed PNG writer (zero zlib symbol conflicts)
// =========================================================================
static uint32_t pngCrc32(const uint8_t *data, size_t len) {
    static uint32_t table[256];
    static bool init = false;
    if (!init) {
        for (uint32_t n = 0; n < 256; ++n) {
            uint32_t c = n;
            for (int k = 0; k < 8; ++k) {
                c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            }
            table[n] = c;
        }
        init = true;
    }
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        c = table[(c ^ data[i]) & 0xFFu] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

static void appendBe32(std::vector<uint8_t> &out, uint32_t v) {
    out.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
    out.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
    out.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
    out.push_back(static_cast<uint8_t>(v & 0xFFu));
}

static void appendPngChunk(std::vector<uint8_t> &out, const char type[4],
                           const uint8_t *data, size_t len) {
    appendBe32(out, static_cast<uint32_t>(len));
    size_t start = out.size();
    out.insert(out.end(), type, type + 4);
    if (len > 0 && data) {
        out.insert(out.end(), data, data + len);
    }
    uint32_t crc = pngCrc32(out.data() + start, 4 + len);
    appendBe32(out, crc);
}

static bool writeRgbaPng(const std::string &path, int width, int height, const uint32_t *argb) {
    if (width <= 0 || height <= 0 || !argb || path.empty()) return false;

    // Build raw scanlines: filter byte 0 + RGB24 per pixel
    const size_t rowBytes = 1 + static_cast<size_t>(width) * 3;
    std::vector<uint8_t> raw(rowBytes * static_cast<size_t>(height));
    uint32_t s1 = 1, s2 = 0;
    for (int y = 0; y < height; ++y) {
        uint8_t *dst = raw.data() + static_cast<size_t>(y) * rowBytes;
        dst[0] = 0; // filter: None
        s1 = (s1 + 0) % 65521u;
        s2 = (s2 + s1) % 65521u;
        const uint32_t *src = argb + static_cast<size_t>(y) * static_cast<size_t>(width);
        for (int x = 0; x < width; ++x) {
            uint32_t px = src[x];
            uint8_t r = static_cast<uint8_t>((px >> 16) & 0xFFu);
            uint8_t g = static_cast<uint8_t>((px >> 8) & 0xFFu);
            uint8_t b = static_cast<uint8_t>(px & 0xFFu);
            dst[1 + x * 3 + 0] = r;
            dst[1 + x * 3 + 1] = g;
            dst[1 + x * 3 + 2] = b;
            s1 = (s1 + r) % 65521u; s2 = (s2 + s1) % 65521u;
            s1 = (s1 + g) % 65521u; s2 = (s2 + s1) % 65521u;
            s1 = (s1 + b) % 65521u; s2 = (s2 + s1) % 65521u;
        }
    }
    uint32_t adler = (s2 << 16) | s1;

    // Wrap raw scanlines in uncompressed zlib stored blocks
    std::vector<uint8_t> zstream;
    zstream.reserve(raw.size() + 64 + (raw.size() / 65535u) * 5);
    zstream.push_back(0x78u);
    zstream.push_back(0x01u);
    size_t offset = 0;
    while (offset < raw.size()) {
        size_t chunk = std::min<size_t>(65535u, raw.size() - offset);
        bool finalBlock = (offset + chunk == raw.size());
        zstream.push_back(finalBlock ? 0x01u : 0x00u);
        uint16_t len16 = static_cast<uint16_t>(chunk);
        uint16_t nlen16 = static_cast<uint16_t>(~len16);
        zstream.push_back(static_cast<uint8_t>(len16 & 0xFFu));
        zstream.push_back(static_cast<uint8_t>((len16 >> 8) & 0xFFu));
        zstream.push_back(static_cast<uint8_t>(nlen16 & 0xFFu));
        zstream.push_back(static_cast<uint8_t>((nlen16 >> 8) & 0xFFu));
        zstream.insert(zstream.end(), raw.begin() + static_cast<ptrdiff_t>(offset),
                       raw.begin() + static_cast<ptrdiff_t>(offset + chunk));
        offset += chunk;
    }
    appendBe32(zstream, adler);

    static const uint8_t kPngSig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    std::vector<uint8_t> png;
    png.reserve(zstream.size() + 128);
    png.insert(png.end(), kPngSig, kPngSig + 8);

    std::vector<uint8_t> ihdr;
    appendBe32(ihdr, static_cast<uint32_t>(width));
    appendBe32(ihdr, static_cast<uint32_t>(height));
    ihdr.push_back(8); // bit depth
    ihdr.push_back(2); // color type: Truecolor RGB
    ihdr.push_back(0); // compression
    ihdr.push_back(0); // filter
    ihdr.push_back(0); // interlace
    appendPngChunk(png, "IHDR", ihdr.data(), ihdr.size());
    appendPngChunk(png, "IDAT", zstream.data(), zstream.size());
    appendPngChunk(png, "IEND", nullptr, 0);

    FILE *fp = std::fopen(path.c_str(), "wb");
    if (!fp) return false;
    bool ok = (std::fwrite(png.data(), 1, png.size(), fp) == png.size());
    std::fclose(fp);
    return ok;
}

static void destroySdlObjects() {
    g_vid.world = {};
    screen.reset();
    dr_sdl_input_set_renderer(nullptr, nullptr, g_vid.width, g_vid.height);
    if (g_vid.texture) {
        SDL_DestroyTexture(g_vid.texture);
        g_vid.texture = nullptr;
    }
    if (g_vid.renderer) {
        SDL_DestroyRenderer(g_vid.renderer);
        g_vid.renderer = nullptr;
    }
    if (g_vid.window) {
        SDL_DestroyWindow(g_vid.window);
        g_vid.window = nullptr;
    }
}

static void ensureSdlWindowAndTexture(int width, int height, bool fullscreen) {
    if (!g_vid.sdlInitialized) {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            std::fprintf(stderr, "[sdl-video] SDL_Init(VIDEO) failed: %s (continuing with software framebuffer)\n",
                         SDL_GetError());
            return;
        }
        g_vid.sdlInitialized = true;
    }

    // Reuse the existing window and renderer across Video_SetMode / screen transitions
    // so macOS never destroys/recreates the window or flickers fullscreen state.
    if (g_vid.window && g_vid.renderer) {
        float curW = 0.0f, curH = 0.0f;
        if (!g_vid.texture || !SDL_GetTextureSize(g_vid.texture, &curW, &curH) ||
            static_cast<int>(curW) != width || static_cast<int>(curH) != height) {
            if (g_vid.texture) {
                SDL_DestroyTexture(g_vid.texture);
                g_vid.texture = nullptr;
            }
            dr_sdl_video_on_window_resized();
            g_vid.texture = SDL_CreateTexture(g_vid.renderer, SDL_PIXELFORMAT_ARGB8888,
                                              SDL_TEXTUREACCESS_STREAMING, width, height);
            if (!g_vid.texture) {
                std::fprintf(stderr, "[sdl-video] SDL_CreateTexture failed: %s\n", SDL_GetError());
                return;
            }
            SDL_SetTextureScaleMode(g_vid.texture, SDL_SCALEMODE_NEAREST);
        }
        dr_sdl_input_set_renderer(g_vid.window, g_vid.renderer, width, height);
        return;
    }

    destroySdlObjects();

    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    bool wantFullscreen = (!g_vid.headless) && (fullscreen || g_vid.startFullscreen);
    if (g_vid.headless) {
        flags |= SDL_WINDOW_HIDDEN;
    } else if (wantFullscreen) {
        flags |= SDL_WINDOW_FULLSCREEN;
    }

    int winW = g_vid.headless ? width : width * 2;
    int winH = g_vid.headless ? height : height * 2;
    if (g_vid.headless) {
        // Optional physical size for reproducible presentation captures.
        int x = 0, y = 0;
        const char *size = SDL_getenv("DR_CAPTURE_SIZE");
        if (!configFile.empty() && size && std::sscanf(size, "%dx%d", &x, &y) == 2 && x >= width &&
            y >= height && x <= 8192 && y <= 8192) {
            flags &= ~SDL_WINDOW_HIGH_PIXEL_DENSITY;
            winW = x;
            winH = y;
        }
    }
    g_vid.window = SDL_CreateWindow("Dark Reign", winW, winH, flags);
    if (!g_vid.window) {
        std::fprintf(stderr, "[sdl-video] SDL_CreateWindow failed: %s\n", SDL_GetError());
        return;
    }
    SDL_SetWindowMinimumSize(g_vid.window, width, height);
    g_vid.fullscreen = wantFullscreen;

    if (!g_vid.headless) {
        g_vid.renderer = SDL_CreateRenderer(g_vid.window, "metal");
    }
    if (!g_vid.renderer) {
        g_vid.renderer = SDL_CreateRenderer(g_vid.window, nullptr);
    }
    if (!g_vid.renderer) {
        std::fprintf(stderr, "[sdl-video] SDL_CreateRenderer failed: %s\n", SDL_GetError());
        destroySdlObjects();
        return;
    }

    if (!g_vid.headless) {
        SDL_SetRenderVSync(g_vid.renderer, settings.vsync ? 1 : 0);
    } else if (g_vid.profileFrames) {
        SDL_SetRenderVSync(g_vid.renderer, 0);
    }

    dr_sdl_video_on_window_resized();

    g_vid.texture = SDL_CreateTexture(g_vid.renderer, SDL_PIXELFORMAT_ARGB8888,
                                      SDL_TEXTUREACCESS_STREAMING, width, height);
    if (!g_vid.texture) {
        std::fprintf(stderr, "[sdl-video] SDL_CreateTexture failed: %s\n", SDL_GetError());
        destroySdlObjects();
        return;
    }
    SDL_SetTextureScaleMode(g_vid.texture, SDL_SCALEMODE_NEAREST);
    dr_sdl_input_set_renderer(g_vid.window, g_vid.renderer, width, height);
}

}  // namespace

extern "C" {

void dr_sdl_video_world(const unsigned char *native, int stride, int span,
                        const unsigned char *fallback, int pitch) {
    g_vid.world = {};
    if (g_vid.width != 640 || g_vid.height != 480 || !native || !fallback ||
        span < BattleSize || battleLayout.spanX(span) == BattleSize || span > BattleMaxSpan ||
        stride < battleLayout.spanX(span) || pitch < BattleWidth())
        return;
    g_vid.world = {native, g_vid.paletteArgb, stride, span, battleLayout.spanX(span)};
    for (int y = 0; y < BattleSize; ++y)
        std::copy_n(fallback + y * pitch, BattleWidth(), g_vid.worldSample[y]);
}

void dr_sdl_video_world_cursor(const unsigned char *pixels, int stride, int x, int y) {
    if (!g_vid.world.pixels) return;
    if (battleLayout.extra()) {
        g_vid.cursor = pixels;
        g_vid.cursorPitch = stride;
        g_vid.cursorX = x;
        g_vid.cursorY = y;
        return;
    }
    for (int sy = std::max(32, y); sy < std::min(32 + BattleSize, y + 32); ++sy)
        for (int sx = std::max(0, x); sx < std::min(BattleSize, x + 32); ++sx)
            if (pixels[(sy - y) * stride + sx - x])
                g_vid.worldSample[sy - 32][sx] |= 256;
}

void dr_sdl_video_world_panel(int left, int top, int right, int bottom) {
    if (!g_vid.world.pixels) return;
    left = std::max(left, 0);
    right = std::min(right, BattleSize);
    if (left >= right) return;
    for (int y = std::max(32, top); y < std::min(bottom, 32 + BattleSize); ++y)
        for (int x = left; x < right; ++x)
            g_vid.worldSample[y - 32][x] |= 256;
}

void dr_sdl_video_movie_area(int width, int height) {
    g_vid.world = {};
    g_vid.movieWidth = width;
    g_vid.movieHeight = height;
}

void dr_sdl_video_configure(int headless, unsigned screenshotFrame, const char *screenshotOutPath) {
    g_vid.headless = (headless != 0);
    g_vid.profileFrames = SDL_getenv("DR_PROFILE_FRAMES") != nullptr;
    g_vid.screenshotFrame = screenshotFrame;
    g_vid.screenshotOutPath = screenshotOutPath ? screenshotOutPath : "";
    g_vid.screenshotSaved = false;
    g_vid.shouldQuit = false;
}

int dr_sdl_video_get_screenshot_saved(void) {
    return g_vid.screenshotSaved ? 1 : 0;
}

unsigned dr_sdl_video_get_flip_count(void) {
    return g_vid.flipCount;
}

int dr_platform_should_quit(void) {
    return g_vid.shouldQuit ? 1 : 0;
}

void dr_sdl_video_capture_now(const char *path) {
    if (!path || !*path || g_vid.rgbaBuffer.empty()) return;
    if (writeRgbaPng(path, g_vid.outputWidth(), g_vid.height, g_vid.rgbaBuffer.data())) {
        g_vid.screenshotSaved = true;
        std::fprintf(stderr, "[sdl-video] captured %s (%dx%d, tick=%u, flip=%u) span=%d\n",
                     path, g_vid.outputWidth(), g_vid.height, g_gameTick, g_vid.flipCount,
                     g_vid.world.pixels ? g_vid.world.span : BattleSize);
    } else {
        std::fprintf(stderr, "[sdl-video] ERROR: failed to capture %s\n", path);
    }
}

void dr_sdl_video_request_quit(void) {
    g_vid.shouldQuit = true;
}

void dr_sdl_video_set_start_fullscreen(int fullscreen) {
    g_vid.startFullscreen = (fullscreen != 0);
}

int dr_sdl_video_is_fullscreen(void) {
    return g_vid.fullscreen ? 1 : 0;
}

int dr_sdl_video_toggle_fullscreen(void) {
    bool next = !g_vid.fullscreen;
    if (g_vid.window) {
        if (!SDL_SetWindowFullscreen(g_vid.window, next)) {
            std::fprintf(stderr, "[sdl-video] SDL_SetWindowFullscreen(%d) failed: %s\n",
                         next ? 1 : 0, SDL_GetError());
            return g_vid.fullscreen ? 1 : 0;
        }
    }
    settings.fullscreen = g_vid.startFullscreen = g_vid.fullscreen = next;
    dr_sdl_video_on_window_resized();
    return g_vid.fullscreen ? 1 : 0;
}

void dr_sdl_video_reset_targets(void) {
    if (g_vid.texture) {
        SDL_DestroyTexture(g_vid.texture);
        g_vid.texture = nullptr;
    }
    if (g_vid.renderer) ensureSdlWindowAndTexture(g_vid.outputWidth(), g_vid.height, g_vid.fullscreen);
    screen.reset();
    dr_sdl_video_on_window_resized();
}

void dr_sdl_video_on_window_resized(void) {
    if (!g_vid.renderer) return;
    int w = 0, h = 0;
    if (SDL_GetRenderOutputSize(g_vid.renderer, &w, &h))
        requestedLayout = BattleLayout::resolve(settings.aspect, w, h);
    screen.resize(g_vid.renderer, g_vid.outputWidth(), g_vid.height);
}

void dr_platform_poll_events(void) {
    if (!g_vid.sdlInitialized) return;
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_EVENT_QUIT) {
            g_vid.shouldQuit = true;
        } else if (ev.type == SDL_EVENT_KEY_DOWN && ev.key.key == SDLK_Q &&
                   (ev.key.mod & SDL_KMOD_GUI)) {
            g_vid.shouldQuit = true;
        } else {
            dr_sdl_input_process_event(&ev);
        }
    }
}

int Video_Initialize(void * /*window*/, int width, int height, int depth, int fullscreen) {
    battleLayout = {};
    g_vid.world = {};
    if (width <= 0 || height <= 0) {
        width = 640;
        height = 480;
    }
    if (width != 640 && width != 800 && width != 1024) {
        width = 640;
        height = 480;
    }
    g_vid.width = width;
    g_vid.height = height;
    g_vid.depth = depth > 0 ? depth : 8;
    // A mode change reuses the existing window, including the user's
    // fullscreen choice made after startup.
    if (!g_vid.window) g_vid.fullscreen = (fullscreen != 0) && !g_vid.headless;
    g_vid.backLocked = false;
    g_vid.preparedThisFrame = false;

    if (g_videoPaletteIntensity <= 0 || g_videoPaletteIntensity > 9) {
        g_videoPaletteIntensity = 5;
    }

    const size_t n = static_cast<size_t>(width) * static_cast<size_t>(height);
    g_vid.backBuffer.assign(n, 0);
    g_vid.rgbaBuffer.assign(n, 0xFF000000u);

    if (!g_vid.paletteLoaded) {
        for (int i = 0; i < 256; ++i) {
            g_vid.unscaledPalette[i].peRed = static_cast<uint8_t>(i);
            g_vid.unscaledPalette[i].peGreen = static_cast<uint8_t>(i);
            g_vid.unscaledPalette[i].peBlue = static_cast<uint8_t>(i);
            g_vid.unscaledPalette[i].peFlags = 0;
        }
        rebuildPaletteLut();
    }

    ensureSdlWindowAndTexture(width, height, g_vid.fullscreen);
    g_vid.initialized = true;
    return 1;
}

void Video_Shutdown(void * /*window*/) {
    destroySdlObjects();
    if (g_vid.sdlInitialized) {
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        g_vid.sdlInitialized = false;
    }
    g_vid.initialized = false;
    g_vid.backLocked = false;
}

int Video_IsFullscreen(void) {
    return g_vid.fullscreen ? 1 : 0;
}

void Video_SetFullscreenDepth(int depth) {
    Video_Initialize(nullptr, 640, 480, depth, g_vid.fullscreen ? 1 : 0);
}

int Video_GetPaletteIntensity(void) {
    if (g_videoPaletteIntensity <= 0) return 5;
    return g_videoPaletteIntensity;
}

void Video_SetPaletteIntensity(int intensity) {
    if (intensity < 1) intensity = 1;
    if (intensity > 9) intensity = 9;
    g_videoPaletteIntensity = static_cast<signed char>(intensity);
    rebuildPaletteLut();
}

int Video_GetBackBufferWidth(void) {
    return g_vid.width;
}

int Engine_GetBackBufferPitch(void) {
    return g_vid.width;
}

int Engine_GetBackBufferHeight(void) {
    return g_vid.height;
}

void *Engine_GetBackBufferPixels(void) {
    if (g_vid.backBuffer.empty()) {
        g_vid.backBuffer.assign(static_cast<size_t>(g_vid.width) * static_cast<size_t>(g_vid.height), 0);
        g_vid.rgbaBuffer.assign(g_vid.backBuffer.size(), 0xFF000000u);
    }
    return g_vid.backBuffer.data();
}

const char *Engine_GraphicsErrorText(int) {
    return "OK";
}

int Engine_LockBackBuffer(void) {
    g_vid.backLocked = true;
    return 0;
}

int Engine_UnlockBackBuffer(void) {
    g_vid.backLocked = false;
    return 0;
}

void Engine_PumpMessages(void) {
    dr_platform_poll_events();
    dr_sdl_input_run_script_for_frame(g_gameTick, g_vid.flipCount);

    if (!g_vid.headless) {
        SDL_Delay(1);
    }
}

int Engine_WritePalette(const void *entriesVoid, int first, int count) {
    if (!entriesVoid || count <= 0) return 0;
    const auto *entries = static_cast<const PaletteEntryWin *>(entriesVoid);
    if (first < 0) first = 0;
    int end = first + count;
    if (end > 256) end = 256;
    for (int i = first; i < end; ++i) {
        g_vid.unscaledPalette[i] = entries[i];
    }
    g_vid.paletteLoaded = true;
    rebuildPaletteLut();
    return 0;
}

void Video_ClearBackSurface(void) {
    if (!g_vid.backBuffer.empty()) {
        std::memset(g_vid.backBuffer.data(), 0, g_vid.backBuffer.size());
    }
}

void Video_ClearDrawingSurface(void) {
    Video_ClearBackSurface();
}

void Video_ClearPrimarySurface(void) {
    if (!g_vid.rgbaBuffer.empty()) {
        std::fill(g_vid.rgbaBuffer.begin(), g_vid.rgbaBuffer.end(), 0xFF000000u);
    }
}

static void presentRgbaToWindow() {
    if ((!g_vid.headless || g_vid.profileFrames || !pendingCapture.empty()) && g_vid.renderer && g_vid.texture && !g_vid.rgbaBuffer.empty()) {
        SDL_UpdateTexture(g_vid.texture, nullptr, g_vid.rgbaBuffer.data(),
                          g_vid.outputWidth() * static_cast<int>(sizeof(uint32_t)));
        auto r = g_vid.renderer;
        screen.present(r, g_vid.texture, g_vid.outputWidth(), g_vid.height, g_vid.world);
        if (SDL_GetTicks() < noticeUntil) {
            SDL_FRect box{8, 8, float(16 + notice.size() * 8), 24};
            SDL_SetRenderDrawColor(r, 18, 16, 14, 255);
            SDL_RenderFillRect(r, &box);
            SDL_SetRenderDrawColor(r, 255, 190, 74, 255);
            SDL_RenderDebugText(r, 16, 16, notice.c_str());
        }
        if (!pendingCapture.empty()) {
            // Read physical pixels, including the bars. Logical screenshots
            // continue to use the untouched CPU framebuffer.
            SDL_RendererLogicalPresentation mode;
            int w, h;
            SDL_GetRenderLogicalPresentation(r, &w, &h, &mode);
            SDL_SetRenderLogicalPresentation(r, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
            SDL_Surface *raw = SDL_RenderReadPixels(r, nullptr);
            SDL_SetRenderLogicalPresentation(r, w, h, mode);
            SDL_Surface *rgb = raw ? SDL_ConvertSurface(raw, SDL_PIXELFORMAT_ARGB8888) : nullptr;
            bool ok = rgb && rgb->pitch == rgb->w * 4 &&
                      writeRgbaPng(pendingCapture, rgb->w, rgb->h, static_cast<Uint32 *>(rgb->pixels));
            std::fprintf(stderr, "[display] %s %s (%dx%d)\n", ok ? "captured" : "failed",
                         pendingCapture.c_str(), rgb ? rgb->w : 0, rgb ? rgb->h : 0);
            if (rgb) SDL_DestroySurface(rgb);
            if (raw) SDL_DestroySurface(raw);
            pendingCapture.clear();
        }
        SDL_RenderPresent(g_vid.renderer);
    }
}

void dr_sdl_video_set_rgb_palette(const uint8_t *rgb768) {
    if (!rgb768) return;
    for (int i = 0; i < 256; ++i) {
        g_vid.unscaledPalette[i].peRed = rgb768[i * 3 + 0];
        g_vid.unscaledPalette[i].peGreen = rgb768[i * 3 + 1];
        g_vid.unscaledPalette[i].peBlue = rgb768[i * 3 + 2];
        g_vid.unscaledPalette[i].peFlags = 0;
    }
    rebuildPaletteLut();
}

int Video_CopyBackToPrimary(void) {
    convertBackBufferToRgba();
    presentRgbaToWindow();
    return 0;
}

void Video_DrawOnBackSurface(void (*cb)(unsigned char *, int, int, void *), void *ctx) {
    if (!cb) return;
    cb(static_cast<unsigned char *>(Engine_GetBackBufferPixels()), g_vid.width, g_vid.height, ctx);
}

void Video_DrawOnPrimarySurface(void (*cb)(unsigned char *, int, int, void *), void *ctx) {
    Video_DrawOnBackSurface(cb, ctx);
    convertBackBufferToRgba();
    presentRgbaToWindow();
}

int Video_GetMovieSurfaceFormat(void) {
    return 0x22b;
}

int Engine_PrepareFlip(void) {
    convertBackBufferToRgba();
    g_vid.preparedThisFrame = true;
    return 0;
}

int Engine_Flip(void) {
    if (!g_vid.preparedThisFrame) {
        convertBackBufferToRgba();
    }
    g_vid.preparedThisFrame = false;
    ++g_vid.flipCount;

    presentRgbaToWindow();

    dr_platform_poll_events();
    dr_sdl_input_run_script_for_frame(g_gameTick, g_vid.flipCount);

    // Measure the entire interval (including simulation and SDL submission).
    // In a hidden window this enables real presentation without the 60 Hz cap.
    if (g_vid.profileFrames && g_vid.renderer && g_gameTick) {
        static Uint64 last;
        const Uint64 now = SDL_GetTicksNS();
        if (last) {
            std::fprintf(stderr, "[frame] %s tick=%u span=%d us=%llu\n",
                         SDL_GetRendererName(g_vid.renderer), g_gameTick,
                         g_vid.world.pixels ? g_vid.world.span : BattleSize,
                         static_cast<unsigned long long>((now - last) / 1000));
        }
        last = now;
    }

    if (!g_vid.headless) {
        constexpr uint64_t kTargetFrameNs = 16666667ull; // 60 Hz (DirectDraw DDFLIP_WAIT)
        // Advance from the previous deadline. Starting a fresh 16.67 ms
        // interval after every late wakeup costs ~3 FPS on macOS. Discard
        // missed deadlines after stalls instead of bursting to catch up.
        const uint64_t now = SDL_GetTicksNS();
        if (now < g_vid.nextFlipNs) {
            SDL_DelayNS(g_vid.nextFlipNs - now);
            g_vid.nextFlipNs += kTargetFrameNs;
        } else {
            g_vid.nextFlipNs = now + kTargetFrameNs;
        }
    }

    if (!g_vid.screenshotSaved && !g_vid.screenshotOutPath.empty() &&
        g_vid.screenshotFrame > 0 && g_gameTick >= g_vid.screenshotFrame) {
        if (writeRgbaPng(g_vid.screenshotOutPath, g_vid.outputWidth(), g_vid.height, g_vid.rgbaBuffer.data())) {
            g_vid.screenshotSaved = true;
            std::fprintf(stderr, "[sdl-video] saved screenshot %s (%dx%d, tick=%u, flip=%u)\n",
                         g_vid.screenshotOutPath.c_str(), g_vid.outputWidth(), g_vid.height,
                         g_gameTick, g_vid.flipCount);
            g_vid.shouldQuit = true;
        } else {
            std::fprintf(stderr, "[sdl-video] ERROR: failed to write screenshot %s\n",
                         g_vid.screenshotOutPath.c_str());
        }
    }
    return 0;
}

} // extern "C"

namespace display {
const Settings &current() {
    return settings;
}

void init(const std::string &profile, bool forceFullscreen) {
    configFile = profile.empty() ? "" : profile + "/modernized.ini";
    settings = configFile.empty() ? Settings{} : read(configFile);
    storedFullscreen = settings.fullscreen;
    forced = forceFullscreen;
    settings.fullscreen |= forced;
    dr_sdl_video_set_start_fullscreen(settings.fullscreen);
}

void apply(Settings value) {
    if (g_vid.window && !g_vid.headless && value.fullscreen != g_vid.fullscreen)
        value.fullscreen = dr_sdl_video_toggle_fullscreen() != 0;
    if (g_vid.renderer && !g_vid.headless && value.vsync != settings.vsync &&
        !SDL_SetRenderVSync(g_vid.renderer, value.vsync ? 1 : 0))
        value.vsync = settings.vsync;
    g_vid.startFullscreen = value.fullscreen;
    settings = value;
    dr_sdl_video_on_window_resized();
}

void commit() {
    if (configFile.empty() || preview) return;
    Settings stored = settings;
    if (forced && settings.fullscreen)
        stored.fullscreen = storedFullscreen;
    else
        forced = false;
    if (!write(configFile, stored)) {
        notice = "Cannot save modernized.ini";
        noticeUntil = SDL_GetTicks() + 2500;
    }
}

void beginPreview() {
    saved = settings;
    preview = true;
}

void endPreview(bool accept) {
    preview = false;
    if (accept)
        commit();
    else
        apply(saved);
}

void shortcut(bool crt) {
    Settings s = settings;
    if (crt) {
        s.preset(CRT((int(s.crt) + 1) % 4));
        notice = std::string("CRT: ") + crtNames[int(s.crt)];
    } else {
        s.scale = Scale((int(s.scale) + 1) % 4);
        notice = std::string("Scale: ") + scaleNames[int(s.scale)];
    }
    noticeUntil = SDL_GetTicks() + 1600;
    apply(s);
    commit();
}

void capture(const std::string &path) {
    if (!path.empty() && path.find_first_of("/\\:") == path.npos && path.ends_with(".png"))
        pendingCapture = path;
}

void correctMouse(float &x, float &y) {
    if (!screen.curve) return;
    x /= g_vid.outputWidth();
    y /= g_vid.height;
    unwarp(x, y, screen.curve);
    x *= g_vid.outputWidth();
    y *= g_vid.height;
}

void describe(char *text, int size) {
    int w = 0, h = 0;
    SDL_FRect rect{};
    if (g_vid.renderer) {
        SDL_GetRenderOutputSize(g_vid.renderer, &w, &h);
        SDL_GetRenderLogicalPresentationRect(g_vid.renderer, &rect);
    }
    std::snprintf(text, size, "%dx%d  /  %dx%d  /  %.2fx %s", w, h, g_vid.outputWidth(), g_vid.height,
                  rect.h / g_vid.height, scaleNames[int(screen.effective)]);
}
} // namespace display

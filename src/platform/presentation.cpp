#include "presentation.h"
#include "battle_camera.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace display {
void Presentation::reset() {
    for (auto t : {up, glow, lines, grille, world, worldUp, composite})
        if (t) SDL_DestroyTexture(t);
    up = glow = lines = grille = world = worldUp = composite = nullptr;
    vertices.clear();
    indices.clear();
    ow = oh = 0;
    curve = gain = 0;
    failed = false;
    canUpscaleWorld = true;
}

static SDL_Texture *target(SDL_Renderer *r, int w, int h) {
    auto t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, w, h);
    if (t) SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
    return t;
}

static SDL_Texture *mask(SDL_Renderer *r, int w, int h, const Uint32 *pixels) {
    auto t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, w, h);
    if (t &&
        (!SDL_UpdateTexture(t, nullptr, pixels, w * 4) || !SDL_SetTextureBlendMode(t, SDL_BLENDMODE_MOD))) {
        SDL_DestroyTexture(t);
        return nullptr;
    }
    return t;
}

void Presentation::resize(SDL_Renderer *r, int w, int h) {
    int x = 0, y = 0;
    if (!SDL_GetRenderOutputSize(r, &x, &y) || x <= 0 || y <= 0) return;
    if (ow == x && oh == y && width == w && height == h && built == current()) return;
    reset();
    width = w;
    height = h;
    ow = x;
    oh = y;
    built = current();
    effective = resolve(built.scale, w, h, x, y);
    // SDL keeps the viewport and window-to-logical input transform in sync.
    SDL_SetRenderLogicalPresentation(r, w, h,
                                     effective == Scale::Integer ? SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
                                                                 : SDL_LOGICAL_PRESENTATION_LETTERBOX);
    prepare(r);
}

void Presentation::prepare(SDL_Renderer *r) {
    SDL_FRect view{};
    SDL_GetRenderLogicalPresentationRect(r, &view);
    int w = std::max(1, int(std::round(view.w))), h = std::max(1, int(std::round(view.h)));
    if (effective == Scale::Sharp) {
        int n = std::max(1, std::min(w / width, h / height));
        up = target(r, width * n, height * n);
        if (!up) effective = Scale::Classic;
    }
    if (built.crt == CRT::Off) return;
    // Band-limit the mask at small scales. A single output row cannot
    // reproduce a scanline. Fade it in as the sample density increases.
    float density = float(h) / height;
    float depth = built.scan * std::clamp(density - 1.f, 0.f, 1.f);
    float tint = built.crt == CRT::Subtle ? .025f : built.crt == CRT::Classic ? .05f : .085f;
    tint *= std::clamp(density - 1, 0.f, 1.f);
    std::vector<Uint32> pixels(std::max(w, h));
    for (int y = 0; y < h; ++y) {
        float phase = 6.2831853f * (y + .5f) / density;
        float trough = .5f + .5f * std::cos(phase);
        // For exact 2x, both samples otherwise land at the same intensity.
        if (h == height * 2) trough = float(y % 2);
        Uint32 shade = Uint32(std::round(255 * std::pow(1 - .85f * depth * trough, 1.f / 2.2f)));
        pixels[y] = 0xff000000u | shade * 0x010101u;
    }
    lines = mask(r, 1, h, pixels.data());
    for (int x = 0; x < w; ++x) {
        Uint32 shade = Uint32(255 * (1 - tint));
        pixels[x] = 0xff000000u | shade * 0x010101u | (255u << (16 - 8 * (x % 3)));
    }
    grille = mask(r, w, 1, pixels.data());
    if (!lines || !grille) return;
    SDL_SetTextureScaleMode(grille, SDL_SCALEMODE_NEAREST);
    gain = .20f * depth + .60f * tint;
    if (built.bloom > 0) glow = target(r, width / 2, height / 2);
    curve = built.curve;
    if (!curve) return;
    // Cache one mesh for the image, its glow and the scanline mask.
    constexpr int n = 40;
    for (int j = 0; j <= n; ++j)
        for (int i = 0; i <= n; ++i) {
            float u = float(i) / n, v = float(j) / n, x = u, y = v;
            warp(x, y, curve);
            vertices.push_back({{x * width, y * height}, {1, 1, 1, 1}, {u, v}});
            if (i && j) {
                int k = j * (n + 1) + i;
                indices.insert(indices.end(), {k - n - 2, k - n - 1, k, k - n - 2, k, k - 1});
            }
        }
}

bool Presentation::draw(SDL_Renderer *r, SDL_Texture *t, float strength) {
    if (!curve) {
        SDL_SetTextureColorModFloat(t, strength, strength, strength);
        bool ok = SDL_RenderTexture(r, t, nullptr, nullptr);
        SDL_SetTextureColorModFloat(t, 1, 1, 1);
        return ok;
    }
    if (vertices.front().color.r != strength)
        for (auto &v : vertices)
            v.color = {strength, strength, strength, 1};
    return SDL_RenderGeometry(r, t, vertices.data(), int(vertices.size()), indices.data(),
                              int(indices.size()));
}

static bool copyTo(SDL_Renderer *r, SDL_Texture *dst, SDL_Texture *src) {
    if (!SDL_SetRenderTarget(r, dst)) return false;
    bool ok = SDL_RenderTexture(r, src, nullptr, nullptr);
    return SDL_SetRenderTarget(r, nullptr) && ok;
}

// Beyond two-to-one minification a bilinear tap misses whole source rows.
// Box-filter pairs during palette expansion on these small displays. In
// particular, 3:1 nearest sampling would alias the dithered fog pattern.
static Uint32 average(Uint32 a, Uint32 b) {
    return (a & b) + (((a ^ b) & 0xfefefefeu) >> 1);
}

static bool uploadWorld(SDL_Texture *world, const WorldLayer &layer, int columns, int n) {
    const bool halve = n < layer.span;
    // Duplicate its final row and column so linear taps never sample stale
    // pixels from a larger span at the bottom/right edge.
    SDL_Rect rect{0, 0, columns + 1, n + 1};
    void *pixels = nullptr;
    int pitch = 0;
    if (!world || !SDL_LockTexture(world, &rect, &pixels, &pitch)) return false;
    const auto pal = layer.palette;
    auto dst = static_cast<Uint32 *>(pixels);
    for (int y = 0; y < n; ++y) {
        const auto row = layer.pixels + (halve ? 2 * y : y) * layer.stride;
        if (halve) {
            const auto next = 2 * y + 1 < layer.span ? row + layer.stride : row;
            for (int x = 0; x < columns; ++x) {
                int i = 2 * x, j = std::min(i + 1, layer.columns - 1);
                dst[x] = average(average(pal[row[i]], pal[row[j]]),
                                 average(pal[next[i]], pal[next[j]]));
            }
        } else {
            for (int x = 0; x < columns; ++x)
                dst[x] = pal[row[x]];
        }
        dst[columns] = dst[columns - 1];
        dst += pitch / sizeof(Uint32);
    }
    std::copy_n(dst - pitch / sizeof(Uint32), columns + 1, dst);
    SDL_UnlockTexture(world);
    return true;
}

bool Presentation::drawWorld(SDL_Renderer *r, SDL_Texture *ui, const WorldLayer &layer) {
    SDL_FRect view{};
    if (!SDL_GetRenderLogicalPresentationRect(r, &view)) return false;
    const float extent = view.h * BattleSize / height;
    const int n = layer.span > 2 * extent ? (layer.span + 1) / 2 : layer.span;
    const int columns = n < layer.span ? (layer.columns + 1) / 2 : layer.columns;
    const float field = float(width - BattleLayout::dock);
    // Reuse a single native texture through the entire zoom animation.
    if (!world)
        world = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                  BattleMaxWidth + 1, BattleMaxSpan + 1);
    if (!uploadWorld(world, layer, columns, n)) return false;
    // Keep whole pixel multiples sharp. Fractional zoom uses interpolation
    // to avoid shimmer, except for explicitly requested nearest magnification.
    int multiple = int(extent / n);
    bool nearest = multiple > 0 && (effective == Scale::Classic || multiple * n == extent);
    SDL_Texture *map = world;
    SDL_FRect src{0, 0, float(columns), float(n)};
    SDL_FRect dstRect{0, 32, field, BattleSize};
    // Match Sharp Bilinear on HiDPI screens. Pre-enlarge by a whole number
    // before the final fractional step, avoiding a sudden blur near 100%.
    if (!nearest && multiple >= 2 && canUpscaleWorld) {
        int side = int(std::ceil(extent)) + 1;
        if (!worldUp) worldUp = target(r, int(std::ceil(view.w)) + 4, side + multiple);
        if (!worldUp) {
            canUpscaleWorld = false;
        } else {
            if (!SDL_SetRenderTarget(r, worldUp)) return false;
            SDL_SetTextureScaleMode(world, SDL_SCALEMODE_NEAREST);
            SDL_FRect padded{0, 0, float(columns + 1), float(n + 1)};
            SDL_FRect enlarged{0, 0, padded.w * multiple, padded.h * multiple};
            bool ok = SDL_RenderTexture(r, world, &padded, &enlarged);
            if (!SDL_SetRenderTarget(r, nullptr) || !ok) return false;
            src.w = float(columns * multiple);
            src.h = float(n * multiple);
            map = worldUp;
        }
    }
    SDL_SetTextureScaleMode(map, nearest ? SDL_SCALEMODE_NEAREST : SDL_SCALEMODE_LINEAR);
    // Only CRT needs a combined image for the warp and bloom passes.
    if (lines && grille) {
        int w = std::max(1, int(std::round(view.w))), h = std::max(1, int(std::round(view.h)));
        if (!composite) composite = target(r, w, h);
        if (!composite || !SDL_SetRenderTarget(r, composite) || !SDL_RenderClear(r)) return false;
        dstRect = {0, 32.f * h / height, field * w / width, float(BattleSize * h) / height};
    }
    bool ok = SDL_RenderTexture(r, map, &src, &dstRect) &&
              SDL_SetTextureBlendMode(ui, SDL_BLENDMODE_BLEND) &&
              SDL_RenderTexture(r, ui, nullptr, nullptr);
    if (!SDL_SetTextureBlendMode(ui, SDL_BLENDMODE_NONE)) ok = false;
    if (composite && !SDL_SetRenderTarget(r, nullptr)) ok = false;
    return ok;
}

bool Presentation::compose(SDL_Renderer *r, SDL_Texture *source, const WorldLayer &layer) {
    if (up && !copyTo(r, up, source)) return false;
    SDL_Texture *image = up ? up : source;
    if (layer.pixels) {
        if (!drawWorld(r, image, layer)) return false;
        if (!composite) return true;
        image = source = composite;
    }
    if (!draw(r, image)) return false;
    if (!lines || !grille) return true;
    if (!draw(r, lines) || !SDL_RenderTexture(r, grille, nullptr, nullptr)) return false;
    // Split compensation between the original and a small, bilinearly
    // downsampled halo. Black stays black, including during palette fades.
    auto add = [&](SDL_Texture *t, float amount) {
        if (amount <= 0) return true;
        if (!SDL_SetTextureBlendMode(t, SDL_BLENDMODE_ADD)) return false;
        bool ok = draw(r, t, amount);
        SDL_SetTextureBlendMode(t, SDL_BLENDMODE_NONE);
        return ok;
    };
    float halo = glow ? std::min(.25f, built.bloom) * .6f : 0;
    if (glow) {
        SDL_SetTextureScaleMode(source, SDL_SCALEMODE_LINEAR);
        bool ok = copyTo(r, glow, source);
        if (source != composite) SDL_SetTextureScaleMode(source, SDL_SCALEMODE_NEAREST);
        if (!ok || !add(glow, halo)) return false;
    }
    return add(image, std::max(0.f, gain - halo * .75f));
}

void Presentation::present(SDL_Renderer *r, SDL_Texture *source, int w, int h, const WorldLayer &layer) {
    resize(r, w, h);
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);
    // Preserve alpha while scaling the UI to the sharp-bilinear intermediate.
    // The RGB channels are also a complete fallback if composition fails.
    if (layer.pixels) SDL_SetTextureBlendMode(source, SDL_BLENDMODE_NONE);
    if (!failed && compose(r, source, layer)) return;
    if (!failed) {
        std::fprintf(stderr, "[display] Using flat nearest fallback: %s\n", SDL_GetError());
        failed = true;
        curve = 0;
        effective = Scale::Classic;
        SDL_SetRenderTarget(r, nullptr);
        SDL_SetRenderLogicalPresentation(r, w, h, SDL_LOGICAL_PRESENTATION_LETTERBOX);
        SDL_RenderClear(r);
    }
    SDL_RenderTexture(r, source, nullptr, nullptr);
}
} // namespace display

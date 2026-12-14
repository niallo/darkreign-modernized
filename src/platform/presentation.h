#pragma once
#include "display.h"
#include <SDL3/SDL.h>
#include <vector>

namespace display {
struct WorldLayer {
    const Uint8 *pixels = nullptr;
    const Uint32 *palette = nullptr;
    int stride = 0, span = 0, columns = span;
};

class Presentation {
    SDL_Texture *up = nullptr, *glow = nullptr, *lines = nullptr, *grille = nullptr;
    SDL_Texture *world = nullptr, *worldUp = nullptr, *composite = nullptr;
    std::vector<SDL_Vertex> vertices;
    std::vector<int> indices;
    int width = 0, height = 0, ow = 0, oh = 0;
    Settings built;
    float gain = 0;
    bool failed = false, canUpscaleWorld = true;
    void prepare(SDL_Renderer *r);
    bool draw(SDL_Renderer *r, SDL_Texture *t, float strength = 1);
    bool drawWorld(SDL_Renderer *r, SDL_Texture *ui, const WorldLayer &layer);
    bool compose(SDL_Renderer *r, SDL_Texture *source, const WorldLayer &layer);

  public:
    Scale effective = Scale::Classic;
    float curve = 0;
    void reset();
    void resize(SDL_Renderer *r, int w, int h);
    void present(SDL_Renderer *r, SDL_Texture *source, int w, int h, const WorldLayer &layer = {});
};
} // namespace display

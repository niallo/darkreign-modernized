#pragma once
#include "display.h"
#include <SDL3/SDL.h>
#include <vector>

namespace display {
class Presentation {
    SDL_Texture *up = nullptr, *glow = nullptr, *lines = nullptr, *grille = nullptr;
    std::vector<SDL_Vertex> vertices;
    std::vector<int> indices;
    int width = 0, height = 0, ow = 0, oh = 0;
    Settings built;
    float gain = 0;
    bool failed = false;
    void prepare(SDL_Renderer *r);
    bool draw(SDL_Renderer *r, SDL_Texture *t, float strength = 1);
    bool compose(SDL_Renderer *r, SDL_Texture *source);

  public:
    Scale effective = Scale::Classic;
    float curve = 0;
    void reset();
    void resize(SDL_Renderer *r, int w, int h);
    void present(SDL_Renderer *r, SDL_Texture *source, int w, int h);
};
} // namespace display

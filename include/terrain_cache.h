#pragma once

// Fixed storage for the largest camera, independent of the current zoom.
// Keep the original 20x20 water-animation lattice and its RNG/timer sequence.
// A multiple of 20 lets us map any ring cell back to its animation slot.
namespace TerrainCache {
constexpr int Tile = 24;
constexpr int AnimationSide = 20;
constexpr int Side = 3 * AnimationSide;
constexpr int Slots = Side * Side;
constexpr int Pixels = Side * Tile;

constexpr int viewTiles(int span) {
    // Include a partially clipped leading tile (offset 0..23).
    return (span + 2 * (Tile - 1)) / Tile;
}

constexpr int slot(int x, int y) {
    return (y % Side) * Side + x % Side;
}

constexpr int animationSlot(int x, int y) {
    return (y % AnimationSide) * AnimationSide + x % AnimationSide;
}
} // namespace TerrainCache

extern "C" unsigned char g_mapViewTileFlags[TerrainCache::Slots];

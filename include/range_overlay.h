#pragma once
#include <array>
#include <cstddef>
#include <vector>

struct PartType;
namespace ranges {
enum Mask : unsigned short {
    Sight = 1,
    Ground = 2,
    Air = 4,
    Dead = 8,
    Clear = 16,
    Blocked = 32,
    Unknown = 64,
    AirClear = 128,
    AirBlocked = 256,
    AirUnknown = 512,
    AirDead = 1024
};
struct Weapon {
    int minimum, maximum;
    bool ground, air, indirect;
    bool operator==(const Weapon &) const = default;
};
// Value snapshot only. Modes 0..4 are SquadMember::field08. Building
// dimensions are signed four-bit values, parts have four slots each.
constexpr int BuildingMode = 5;
struct Source {
    int x{}, y{}, mode{}, sight{}, modifier{};
    int left{}, top{}, width{}, height{};
    std::array<unsigned char, 49> offsets{};
    std::array<signed char, 49> projected{};
    bool placement{};
    std::array<Weapon, 12> weapons{};
    int count{};
    void add(const PartType *);
    int offset(int tx, int ty) const;
    bool operator==(const Source &) const = default;
};
struct Coverage {
    Source source;
    int radius = -1;
    std::vector<int> heights;
    std::vector<unsigned short> tiles;
    int index(int dx, int dy) const { return (dy + radius) * (2 * radius + 1) + dx + radius; }
    int at(int dx, int dy) const;
    // sample returns -1 for unknown, -2 outside the map (zero elevation in Fog.c).
    bool update(const Source &, int limit, int (*sample)(int, int));

  private:
    void evaluate();
};
void paint(const std::vector<Coverage> &, std::size_t count, bool individual, const Source *ghost);
void reset();
void draw(bool placement);
} // namespace ranges

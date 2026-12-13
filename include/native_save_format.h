#pragma once

#include <bit>
#include <stdint.h>

// Version 2 adds a command journal. Version 3 adds local production edits.
// Version 4 records enhanced player pathfinding in the command journal.
// The snapshot uses consecutive little-endian records. Keep the
// representation identical across LLP64 and LP64 and bump the version for
// incompatible changes. No host pointers, native long fields or padding.
namespace NativeSave {

inline constexpr uint32_t kLp64SaveMagic = 0x44523634u; // "DR64"
inline constexpr uint32_t kLp64SaveVersion = 4u;
// Bound the time spent advancing a scenario on a malformed save.
inline constexpr uint32_t kMaxReplayTicks = 2000000;

struct SavedTeamState {
    int32_t type;
    int32_t value04;
    int32_t funds;
    int32_t side;
    int32_t relationships[9];
    int32_t values44[9];
    int32_t values68[9];
};

struct SavedUnitState {
    int32_t id;
    int32_t teamIndex;
    uint32_t flags;
    int32_t order;
    uint32_t orderTick;
    int32_t destinationX;
    int32_t destinationY;
    int32_t tenacity;
    int32_t autonomy;
    int32_t selfPreservation;
    int32_t health;
    int32_t specialMode;
    int32_t x;
    int32_t y;
    int32_t moveDestinationX;
    int32_t moveDestinationY;
};

struct SavedBuildingState {
    int32_t id;
    int32_t team;
    int32_t state;
    int32_t timerRemaining;
    int32_t health;
};

struct SavedCoreHeader {
    uint32_t magic;
    uint32_t version;
    uint32_t gameTick;
    int32_t viewTeam;
    int32_t mapViewX;
    int32_t mapViewY;
    int32_t mapWidth;
    int32_t mapHeight;
    uint32_t unitCount;
    uint32_t buildingCount;
    SavedTeamState teams[9];
};

// Runtime diagnostics, reported only after a successful replacement.
struct WriteResult {
    SavedCoreHeader header;
    uint32_t payloadSize;
    uint32_t crc;
};

static_assert(std::endian::native == std::endian::little);
static_assert(sizeof(SavedTeamState) == 124);
static_assert(sizeof(SavedCoreHeader) == 1156);
static_assert(sizeof(SavedUnitState) == 64);
static_assert(sizeof(SavedBuildingState) == 20);

} // namespace NativeSave

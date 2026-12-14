#pragma once
#include <cstddef>
// Native home building handle occupies 944..959. Keep ten local group
// bytes after it and before the cargo list at 976 on both 64-bit ABIs.
inline constexpr int groupOffset = sizeof(void*) == 8 ? 960 : 0x2dc;
struct GroupUnit {
    void *type;
    int id;
    unsigned char pad[sizeof(void*) == 8 ? 12 : 8];
    unsigned char teamIndex;
    unsigned char rest[groupOffset - (sizeof(void*) == 8 ? 25 : 17)];
    unsigned char groupMembership[10];
};
static_assert(offsetof(GroupUnit,groupMembership)==groupOffset);

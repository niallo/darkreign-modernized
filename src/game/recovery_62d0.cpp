// Retail RVA: 0x62d0 (size 39 B)
// Queue symbol: provisional_sub_62d0

#include <stdlib.h>

#pragma intrinsic(abs)

struct GridPoint {
    int x;
    int y;
};

extern "C" int __fastcall GridPoint_ManhattanDistance(const GridPoint* first, const GridPoint* second) {
    int dy = abs(first->y - second->y);
    int dx = abs(first->x - second->x);
    return dx + dy;
}

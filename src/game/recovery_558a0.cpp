// Retail RVA: 0x558a0 (26 B, [0x558a0, 0x558ba))
// Profile: vc42-squad
// Binding: @AimVector_Direction@4

#include <math.h>

struct AimVector {
    float x;
    float y;
};

extern "C" {
unsigned int __fastcall AimVector_Direction(const AimVector *vec) {
    double angle = atan2((double)(-vec->y), (double)vec->x);
    return ((unsigned int)(int)(angle * 2670176.8573717833)) & 0x00FFFFFFu;
}
}

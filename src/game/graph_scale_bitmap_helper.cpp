#include <math.h>

#include "graph.h"

// Retail RVA 0x9e250 [0x9e250, 0x9e369), 281 bytes (provisional_sub_9e250).
// Fills a bitmap with clockwise polar-angle values mapped from [0, 2*pi) to [0, 254],
// setting the center pixel (width / 2, height / 2) to 254 (0xfe).
extern "C" {
extern const double g_graphAngleTwoPiDouble; // RVA 0x1b23d8: 6.283185308
extern const float g_graphAngleZero;         // RVA 0x1b23e0: 0.0f
extern const float g_graphAngleTwoPiFloat;   // RVA 0x1b23e4: 6.283185308f
extern const float g_graphAngleMaxByte;      // RVA 0x1b23e8: 254.0f
extern const double g_graphAngleInvTwoPi;    // RVA 0x1b23f0: 1.0 / 6.283185308

void __fastcall Graph_ScaleBitmapHelper(GraphBitmap *bitmap) {
    const int width = bitmap->width;
    const int height = bitmap->height;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (x == width / 2 && y == height / 2) {
                bitmap->pixels[y * width + x] = 254;
            } else {
                float angle = static_cast<float>(atan2(static_cast<double>(x - width / 2),
                                                       static_cast<double>(height / 2 - y)));
                while (angle < g_graphAngleZero) {
                    angle += g_graphAngleTwoPiFloat;
                }
                while (angle >= g_graphAngleTwoPiDouble) {
                    angle -= g_graphAngleTwoPiFloat;
                }
                bitmap->pixels[y * width + x] =
                    static_cast<unsigned char>(static_cast<int>((angle * g_graphAngleMaxByte) * g_graphAngleInvTwoPi));
            }
        }
    }
}
}

#pragma once

struct GraphClipRect;
struct GraphBitmap;

// Both trailing arguments are optional pointers, including on LLP64.
extern "C" void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text,
    int limit, int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);

inline void provisional_sub_5a900(int x, int y, const char *text, int limit, int index,
    const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest) {
    provisional_sub_5a900(x, y, reinterpret_cast<const unsigned char *>(text),
                          limit, index, remap, clip, dest);
}

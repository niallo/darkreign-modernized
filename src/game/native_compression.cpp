#include "zlib_internal.h"

extern "C" {
int zlib_deflate_fast(ZlibDeflateState *, int);
int provisional_sub_197b00(ZlibDeflateState *, int);

extern const ZlibDeflateConfig zlib_configuration_table[10] = {
    {0, 0, 0, 0, zlib_deflate_stored},
    {4, 4, 8, 4, zlib_deflate_fast},
    {4, 5, 16, 8, zlib_deflate_fast},
    {4, 6, 32, 32, zlib_deflate_fast},
    {4, 4, 16, 16, provisional_sub_197b00},
    {8, 16, 32, 32, provisional_sub_197b00},
    {8, 16, 128, 128, provisional_sub_197b00},
    {8, 32, 128, 256, provisional_sub_197b00},
    {32, 128, 258, 1024, provisional_sub_197b00},
    {32, 258, 258, 4096, provisional_sub_197b00},
};

extern const int zlib_extra_lbits[29] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
    3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0,
};
extern const int zlib_extra_dbits[30] = {
    0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6,
    7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13,
};
extern const unsigned char zlib_bl_order[19] = {
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2,
    14, 1, 15,
};
unsigned int g_zlibBitLengthOrder[19] = {
    16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2,
    14, 1, 15,
};
extern const unsigned int g_zlibCopyLengths[31] = {
    3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31,
    35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258, 0, 0,
};
extern const unsigned int g_zlibCopyLengthExtraBits[31] = {
    0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2,
    3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0, 192, 192,
};
extern const unsigned int g_zlibCopyDistances[30] = {
    1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193,
    257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577,
};
extern const unsigned int g_zlibCopyDistanceExtraBits[30] = {
    0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6,
    7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13,
};
unsigned int g_zlibInflateMask[17] = {
    0, 1, 3, 7, 15, 31, 63, 127, 255, 511, 1023, 2047, 4095, 8191, 16383, 32767,
    65535,
};

extern ZlibCtData zlib_static_ltree[];
extern ZlibCtData zlib_static_dtree[];
static const int repeatBits[19] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 3, 7
};
ZlibStaticTreeDesc zlib_static_l_desc = {zlib_static_ltree, zlib_extra_lbits, 257, 286, 15, 0};
ZlibStaticTreeDesc zlib_static_d_desc = {zlib_static_dtree, zlib_extra_dbits, 0, 30, 15, 0};
ZlibStaticTreeDesc zlib_static_bl_desc = {nullptr, repeatBits, 0, 19, 7, 0};

// Level zero writes stored blocks. Keep space for the five-byte block
// header in the pending buffer and flush before the input window slides.
int zlib_deflate_stored(ZlibDeflateState *state, int flush) {
    const unsigned capacity = state->litBufsize * 4 - 5;
    const unsigned limit = capacity < 65535 ? capacity : 65535;
    auto emit = [state](bool last) {
        auto *data = reinterpret_cast<char *>(state->window + state->blockStart);
        zlib_tr_flush_block(state, data, state->strStart - state->blockStart, last);
        state->blockStart = state->strStart;
        zlib_flush_pending(state->stream);
    };
    for (;;) {
        if (!state->lookahead) {
            zlib_fill_window(state);
            if (!state->lookahead) break;
        }
        const unsigned available = limit - (state->strStart - state->blockStart);
        const unsigned count = state->lookahead < available ? state->lookahead : available;
        state->strStart += count;
        state->lookahead -= count;
        if (count == available || state->strStart - state->blockStart >= state->wSize - 262) {
            emit(false);
            if (!state->stream->availOut) return ZLIB_BLOCK_NEED_MORE;
        }
    }
    if (flush == ZLIB_NO_FLUSH) return ZLIB_BLOCK_NEED_MORE;
    emit(flush == ZLIB_FINISH);
    if (flush == ZLIB_FINISH)
        return state->stream->availOut ? ZLIB_BLOCK_FINISH_DONE : ZLIB_BLOCK_FINISH_STARTED;
    return state->stream->availOut ? ZLIB_BLOCK_DONE : ZLIB_BLOCK_NEED_MORE;
}
} // extern "C"

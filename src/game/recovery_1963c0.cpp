// GOG 2.1.0.46 DKREIGN.EXE decoded [0x1963b8, 0x196577) (447 bytes).
// Queue entry was 0x1963c0 (439 bytes), 8 bytes past the true prologue at 0x1963b8.
// Retail routine: _Zlib_DeflateSetDictionary (zlib 1.0.4 deflate.c deflateSetDictionary, __cdecl).
//
// Validates stream, stream->state, dictionary, and state->status == INIT_STATE (42),
// returning Z_STREAM_ERROR (-2) otherwise. Updates stream->adler via _zlib_adler32.
// If dictLength < MIN_MATCH (3), returns Z_OK (0) immediately. Otherwise clamps length
// to state->wSize - MIN_LOOKAHEAD (262), advances dictionary if truncated, copies the
// dictionary into state->window, sets state->strstart and state->blockStart to length,
// seeds state->insH from the first two bytes, and inserts all 3-byte strings into the
// hash chain (state->head / state->prev).
//
// Direct callees:
//   - RVA 0x198bf0: _zlib_adler32 (claimed in src/zlib_compress_helper.cpp)

#include <string.h>

enum {
    ZLIB_OK = 0,
    ZLIB_STREAM_ERROR = -2,
    ZLIB_INIT_STATE = 42,
    ZLIB_MIN_MATCH = 3,
    ZLIB_MAX_MATCH = 258,
    ZLIB_MIN_LOOKAHEAD = ZLIB_MAX_MATCH + ZLIB_MIN_MATCH + 1
};

struct ZlibDeflateState;

struct ZlibStream {
    unsigned char *nextIn;      // +0x00
    unsigned int availIn;       // +0x04
    unsigned long totalIn;      // +0x08
    unsigned char *nextOut;     // +0x0c
    unsigned int availOut;      // +0x10
    unsigned long totalOut;     // +0x14
    const char *msg;            // +0x18
    ZlibDeflateState *state;    // +0x1c
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size); // +0x20
    void (__cdecl *zfree)(void *opaque, void *address);                           // +0x24
    void *opaque;               // +0x28
    int dataType;               // +0x2c
    unsigned long adler;        // +0x30
    unsigned long reserved;     // +0x34
};

struct ZlibDeflateState {
    ZlibStream *stream;         // +0x00
    int status;                 // +0x04
    unsigned char *pendingBuf;  // +0x08
    unsigned char *pendingOut;  // +0x0c
    int pending;                // +0x10
    int noheader;               // +0x14
    unsigned char dataType;     // +0x18
    unsigned char method;       // +0x19
    int lastFlush;              // +0x1c
    unsigned int wSize;         // +0x20
    unsigned int wBits;         // +0x24
    unsigned int wMask;         // +0x28
    unsigned char *window;      // +0x2c
    unsigned long windowSize;   // +0x30
    unsigned short *prev;       // +0x34
    unsigned short *head;       // +0x38
    unsigned int insH;          // +0x3c
    unsigned int hashSize;      // +0x40
    unsigned int hashBits;      // +0x44
    unsigned int hashMask;      // +0x48
    unsigned int hashShift;     // +0x4c
    long blockStart;            // +0x50
    unsigned int matchLength;   // +0x54
    unsigned int prevMatch;     // +0x58
    int matchAvailable;         // +0x5c
    unsigned int strstart;      // +0x60
};

extern "C" {
unsigned long __cdecl zlib_adler32(unsigned long adler, const unsigned char *buf, unsigned int len);

int __cdecl Zlib_DeflateSetDictionary(ZlibStream *stream, const unsigned char *dictionary, unsigned int dictLength) {
    ZlibDeflateState *state;
    unsigned int length = dictLength;
    unsigned int n;
    unsigned int hashHead = 0;

    if (stream == 0 || stream->state == 0 || dictionary == 0 ||
        stream->state->status != ZLIB_INIT_STATE) {
        return ZLIB_STREAM_ERROR;
    }

    state = stream->state;
    stream->adler = zlib_adler32(stream->adler, dictionary, dictLength);

    if (length < ZLIB_MIN_MATCH) {
        return ZLIB_OK;
    }
    if (length > state->wSize - ZLIB_MIN_LOOKAHEAD) {
        length = state->wSize - ZLIB_MIN_LOOKAHEAD;
        dictionary += dictLength - length;
    }
    memcpy(state->window, dictionary, length);
    state->strstart = length;
    state->blockStart = (long)length;

    state->insH = state->window[0];
    state->insH = ((state->insH << state->hashShift) ^ state->window[1]) & state->hashMask;

    for (n = 0; n <= length - ZLIB_MIN_MATCH; n++) {
        state->insH = ((state->insH << state->hashShift) ^ state->window[n + (ZLIB_MIN_MATCH - 1)]) & state->hashMask;
        state->prev[n & state->wMask] = (unsigned short)(hashHead = state->head[state->insH]);
        state->head[state->insH] = (unsigned short)n;
    }
    if (hashHead) {
        hashHead = 0;
    }
    return ZLIB_OK;
}
}

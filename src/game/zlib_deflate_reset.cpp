// GOG 2.1.0.46 DKREIGN.EXE decoded [0x196577, 0x196679) (258 bytes).
// Retail routine: _Zlib_DeflateReset (zlib 1.0.4 deflate.c deflateReset, __cdecl).
//
// Validates stream, stream->state, stream->zalloc, and stream->zfree (returning
// Z_STREAM_ERROR / -2 if any is null), resets stream counters/message/dataType/adler,
// resets deflate_state pending buffer pointers, clears negative noheader flag,
// sets state->status to BUSY_STATE (113) when noheader != 0 or INIT_STATE (42)
// otherwise, clears state->lastFlush to Z_NO_FLUSH (0), and reinitializes Huffman
// trees and longest-match state via _zlib_tr_init and _zlib_lm_init.
//
// Direct callees:
//   - RVA 0x198de0: _zlib_tr_init (claimed in src/zlib_tr_init.cpp)
//   - RVA 0x196e46: _zlib_lm_init (zlib 1.0.4 deflate.c lm_init, __cdecl)

enum {
    ZLIB_OK = 0,
    ZLIB_NO_FLUSH = 0,
    ZLIB_STREAM_ERROR = -2,
    ZLIB_UNKNOWN = 2,
    ZLIB_INIT_STATE = 42,
    ZLIB_BUSY_STATE = 113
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
};

extern "C" {
void __cdecl zlib_tr_init(ZlibDeflateState *state);
void __cdecl zlib_lm_init(ZlibDeflateState *state);

int __cdecl Zlib_DeflateReset(ZlibStream *stream) {
    ZlibDeflateState *state;

    if (stream == 0 || stream->state == 0 || stream->zalloc == 0 || stream->zfree == 0) {
        return ZLIB_STREAM_ERROR;
    }

    stream->totalIn = stream->totalOut = 0;
    stream->msg = 0;
    stream->dataType = ZLIB_UNKNOWN;

    state = stream->state;
    state->pending = 0;
    state->pendingOut = state->pendingBuf;

    if (state->noheader < 0) {
        state->noheader = 0;
    }
    state->status = state->noheader ? ZLIB_BUSY_STATE : ZLIB_INIT_STATE;
    stream->adler = 1;
    state->lastFlush = ZLIB_NO_FLUSH;

    zlib_tr_init(state);
    zlib_lm_init(state);

    return ZLIB_OK;
}
}

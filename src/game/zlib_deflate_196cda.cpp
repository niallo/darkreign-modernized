// GOG 2.1.0.46 DKREIGN.EXE decoded [0x196cda, 0x196df9) (287 bytes).
// Queue symbol: provisional_sub_196cda.
// Retail routine: _Zlib_DeflateEnd (zlib 1.0.4 deflate.c deflateEnd, __cdecl).
//
// Frees the deflate state buffers in reverse allocation order (pendingBuf,
// head, prev, window) via stream->zfree(stream->opaque, ptr) when non-null,
// saves state->status, frees state itself, clears stream->state to null, and
// returns ZLIB_DATA_ERROR (-3) if status == ZLIB_BUSY_STATE (113) or
// ZLIB_OK (0) otherwise. Returns ZLIB_STREAM_ERROR (-2) if stream or
// stream->state is null.
//
// Callers:
//   - RVA 0x195f19, 0x195f49 (zlib 1.0.4 compress)
//   - RVA 0x19633c           (zlib 1.0.4 deflateInit2_ allocation-failure cleanup)
// Direct callees: none (indirect calls through stream->zfree at +0x24).
// Data references: none.

enum {
    ZLIB_OK = 0,
    ZLIB_STREAM_ERROR = -2,
    ZLIB_DATA_ERROR = -3,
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
};

extern "C" int __cdecl Zlib_DeflateEnd(ZlibStream *stream) {
    int status;

    if (stream == 0 || stream->state == 0) {
        return ZLIB_STREAM_ERROR;
    }

    if (stream->state->pendingBuf != 0) {
        stream->zfree(stream->opaque, stream->state->pendingBuf);
    }
    if (stream->state->head != 0) {
        stream->zfree(stream->opaque, stream->state->head);
    }
    if (stream->state->prev != 0) {
        stream->zfree(stream->opaque, stream->state->prev);
    }
    if (stream->state->window != 0) {
        stream->zfree(stream->opaque, stream->state->window);
    }

    status = stream->state->status;
    stream->zfree(stream->opaque, stream->state);
    stream->state = 0;

    return status == ZLIB_BUSY_STATE ? ZLIB_DATA_ERROR : ZLIB_OK;
}

// GOG 2.1.0.46 DKREIGN.EXE decoded [0x1980bd, 0x19814b) (142 bytes).
// Queue symbol: provisional_sub_1980bd (zlib 1.0.4 inflate.c inflateEnd, __cdecl).
// Validates stream, stream->state, and stream->zfree (returning Z_STREAM_ERROR
// = -2 if any is null), releases stream->state->blocks via
// Zlib_InflateBlocksFree when non-null, frees stream->state through
// stream->zfree(stream->opaque, stream->state), clears stream->state to null,
// and returns Z_OK (0).
//
// Callers:
//   - RVA 0x196016 (uncompress error cleanup)
//   - RVA 0x196032 (uncompress normal cleanup)
//   - RVA 0x19825c (inflateInit2_ error cleanup)
//   - RVA 0x1982c0 (inflateInit2_ error cleanup)
// Direct callees:
//   - Zlib_InflateBlocksFree at RVA 0x19d673 (unbound; inflate_blocks_free)
// Indirect callees:
//   - stream->zfree at +0x24
// Data references: none.
//
// Retail code at [0x1980bd, 0x19814b) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

enum ZlibStatus {
    ZLIB_OK = 0,
    ZLIB_STREAM_ERROR = -2
};

struct ZlibInflateBlocksState;
struct ZlibStream;

// Layout of zlib 1.0.4 inflate.c internal_state matching retail offsets
// observed in inflateReset [0x198020, 0x1980bd) (mode at +0x00, nowrap at
// +0x0c, blocks at +0x14) and inflateEnd [0x1980bd, 0x19814b) (blocks at
// +0x14).
struct ZlibInflateState {
    int mode;
    union {
        unsigned int method;
        struct {
            unsigned long was;
            unsigned long need;
        } check;
        unsigned int marker;
    } sub;
    int nowrap;
    unsigned int wbits;
    ZlibInflateBlocksState *blocks;
};

// Layout of zlib 1.0.4 z_stream (state at +0x1c, zfree at +0x24, opaque at
// +0x28 directly observed in [0x1980bd, 0x19814b)).
struct ZlibStream {
    unsigned char *nextIn;
    unsigned int availIn;
    unsigned long totalIn;
    unsigned char *nextOut;
    unsigned int availOut;
    unsigned long totalOut;
    const char *msg;
    ZlibInflateState *state;
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size);
    void (__cdecl *zfree)(void *opaque, void *address);
    void *opaque;
    int dataType;
    unsigned long adler;
};

extern "C" int __cdecl Zlib_InflateBlocksFree(
    ZlibInflateBlocksState *blocksState,
    ZlibStream *stream,
    unsigned long *checkOut);

extern "C" int __cdecl Zlib_InflateEnd(ZlibStream *stream) {
    unsigned long check;

    if (stream == 0 || stream->state == 0 || stream->zfree == 0) {
        return ZLIB_STREAM_ERROR;
    }

    if (stream->state->blocks != 0) {
        Zlib_InflateBlocksFree(stream->state->blocks, stream, &check);
    }

    stream->zfree(stream->opaque, stream->state);
    stream->state = 0;
    return ZLIB_OK;
}

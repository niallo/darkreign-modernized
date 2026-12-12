// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19c28a, 0x19c345) (187 bytes).
// Queue symbol: _Zlib_InflateBlocksNew (zlib 1.0.4 infblock.c
// inflate_blocks_new, __cdecl).
// Allocates a 0x3c-byte ZlibInflateBlocksState and its sliding window buffer
// via stream->zalloc, frees the blocks state and returns null if window
// allocation fails, initializes windowEnd, checkFn, and mode (ZLIB_BLOCK_TYPE),
// resets the state via Zlib_InflateBlocksReset, and returns the new state.
//
// Callers:
//   - RVA 0x19829b (Zlib_InflateInit2 in src/zlib_inflate_init2.cpp)
// Direct callees:
//   - Zlib_InflateBlocksReset at RVA 0x19c190 (claimed in src/zlib_19c190.cpp)
// Indirect callees:
//   - stream->zalloc at +0x20
//   - stream->zfree at +0x24
// Data references: none.
//
// Retail code at [0x19c28a, 0x19c345) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

enum ZlibInflateBlockMode {
    ZLIB_BLOCK_TYPE = 0
};

struct ZlibInflateHuft;
struct ZlibInflateCodesState;
struct ZlibStream;

typedef unsigned long (__cdecl *ZlibCheckFn)(
    unsigned long check,
    const unsigned char *buf,
    unsigned int len);

// Layout of zlib 1.0.4 inflate_blocks_statef (0x3c bytes) matching retail
// offsets observed in [0x19c28a, 0x19c345) and src/zlib_19c190.cpp.
struct ZlibInflateBlocksState {
    int mode;                   // +0x00
    union {
        unsigned int left;
        struct {
            unsigned int table;
            unsigned int index;
            unsigned int *blens;
            unsigned int bb;
            ZlibInflateHuft *tb;
        } trees;
        struct {
            ZlibInflateHuft *tl;
            ZlibInflateHuft *td;
            ZlibInflateCodesState *codes;
        } decode;
    } sub;                      // +0x04
    unsigned int last;          // +0x18
    unsigned int bitCount;      // +0x1c
    unsigned long bitBuffer;    // +0x20
    unsigned char *window;      // +0x24
    unsigned char *windowEnd;   // +0x28
    unsigned char *read;        // +0x2c
    unsigned char *write;       // +0x30
    ZlibCheckFn checkFn;        // +0x34
    unsigned long check;        // +0x38
};

// Partial layout of zlib 1.0.4 z_stream (zalloc at +0x20, zfree at +0x24,
// opaque at +0x28 directly observed in [0x19c28a, 0x19c345)).
struct ZlibStream {
    unsigned char *nextIn;
    unsigned int availIn;
    unsigned long totalIn;
    unsigned char *nextOut;
    unsigned int availOut;
    unsigned long totalOut;
    const char *msg;
    void *state;
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size);
    void (__cdecl *zfree)(void *opaque, void *address);
    void *opaque;
    int dataType;
    unsigned long adler;
};

extern "C" void __cdecl Zlib_InflateBlocksReset(
    ZlibInflateBlocksState *blocksState,
    ZlibStream *stream,
    unsigned long *checkOut);

extern "C" ZlibInflateBlocksState *__cdecl Zlib_InflateBlocksNew(
    ZlibStream *stream,
    ZlibCheckFn checkFn,
    unsigned int windowSize)
{
    ZlibInflateBlocksState *blocksState =
        (ZlibInflateBlocksState *)stream->zalloc(
            stream->opaque,
            1,
            sizeof(ZlibInflateBlocksState));
    if (blocksState == 0) {
        return blocksState;
    }

    blocksState->window = (unsigned char *)stream->zalloc(
        stream->opaque,
        1,
        windowSize);
    if (blocksState->window == 0) {
        stream->zfree(stream->opaque, blocksState);
        return 0;
    }

    blocksState->windowEnd = blocksState->window + windowSize;
    blocksState->checkFn = checkFn;
    blocksState->mode = ZLIB_BLOCK_TYPE;
    Zlib_InflateBlocksReset(blocksState, stream, &blocksState->check);
    return blocksState;
}

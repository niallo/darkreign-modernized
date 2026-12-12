// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0x19d673, 0x19d6c4) (81 bytes).
// Queue symbol: _Zlib_InflateBlocksFree (zlib 1.0.4 infblock.c inflate_blocks_free, __cdecl).
//
// Resets the inflate blocks state via Zlib_InflateBlocksReset (RVA 0x19c190),
// frees blocksState->window and blocksState itself via stream->zfree(stream->opaque, ...),
// and returns Z_OK (0).
//
// Callers:
//   - RVA 0x198116 (Zlib_InflateEnd in src/zlib_1980bd.cpp)
// Direct callees:
//   - Zlib_InflateBlocksReset at RVA 0x19c190 (claimed in src/zlib_19c190.cpp)
// Indirect callees:
//   - stream->zfree at +0x24
// Data references: none.
//
// Retail code at [0x19d673, 0x19d6c4) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

struct ZlibInflateHuft;
struct ZlibInflateCodesState;
struct ZlibStream;

typedef unsigned long (__cdecl *ZlibCheckFn)(
    unsigned long check,
    const unsigned char *buf,
    unsigned int len);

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

extern "C" int __cdecl Zlib_InflateBlocksFree(
    ZlibInflateBlocksState *blocksState,
    ZlibStream *stream,
    unsigned long *checkOut)
{
    Zlib_InflateBlocksReset(blocksState, stream, checkOut);
    stream->zfree(stream->opaque, blocksState->window);
    stream->zfree(stream->opaque, blocksState);
    return 0;
}

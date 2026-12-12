// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19c190, 0x19c28a) (250 bytes).
// Queue symbol: provisional_sub_19c190 (zlib 1.0.4 infblock.c
// inflate_blocks_reset, __cdecl).
// Resets an inflate blocks state: saves the current checksum to *checkOut when
// checkFn is non-null, frees any active dynamic-tree length buffer (BTREE /
// DTREE) or active codes decoder and literal/distance Huffman tables (CODES),
// resets mode/bit-buffer/window pointers, and reinitializes check and
// stream->adler through checkFn(0, NULL, 0) when checkFn is non-null.
//
// Callers:
//   - RVA 0x1980a9 (inflateReset)
//   - RVA 0x1986f0 (inflate reset path)
//   - RVA 0x19c330 (inflate_blocks_new)
//   - RVA 0x19d685 (inflate_blocks_free)
// Direct callees:
//   - Zlib_InflateCodesFree at RVA 0x19f085 (unbound; inflate_codes_free)
//   - Zlib_InflateTreesFree at RVA 0x19e2ee (claimed in src/zlib_inflate_trees_free.cpp)
// Indirect callees:
//   - stream->zfree at +0x24 (for BTREE / DTREE blens)
//   - blocksState->checkFn at +0x34
// Data references: none.
//
// Retail code at [0x19c190, 0x19c28a) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

enum ZlibInflateBlockMode {
    ZLIB_BLOCK_TYPE = 0,
    ZLIB_BLOCK_BTREE = 4,
    ZLIB_BLOCK_DTREE = 5,
    ZLIB_BLOCK_CODES = 6
};

struct ZlibInflateHuft;
struct ZlibInflateCodesState;
struct ZlibStream;

typedef unsigned long (__cdecl *ZlibCheckFn)(
    unsigned long check,
    const unsigned char *buf,
    unsigned int len);

// Partial layout of zlib 1.0.4 inflate_blocks_statef matching retail offsets
// observed in [0x19c190, 0x19c28a) and src/zlib_inflate_flush.cpp.
struct ZlibInflateBlocksState {
    int mode;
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
    } sub;
    unsigned int last;
    unsigned int bitCount;
    unsigned long bitBuffer;
    unsigned char *window;
    unsigned char *windowEnd;
    unsigned char *read;
    unsigned char *write;
    ZlibCheckFn checkFn;
    unsigned long check;
};

// Partial layout of zlib 1.0.4 z_stream (zfree at +0x24, opaque at +0x28,
// adler at +0x30 directly observed in [0x19c190, 0x19c28a)).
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

extern "C" void __cdecl Zlib_InflateCodesFree(
    ZlibInflateCodesState *codes,
    ZlibStream *stream);

extern "C" int __cdecl Zlib_InflateTreesFree(
    ZlibInflateHuft *table,
    ZlibStream *stream);

extern "C" void __cdecl Zlib_InflateBlocksReset(
    ZlibInflateBlocksState *blocksState,
    ZlibStream *stream,
    unsigned long *checkOut) {
    if (blocksState->checkFn != 0) {
        *checkOut = blocksState->check;
    }

    if (blocksState->mode == ZLIB_BLOCK_BTREE ||
        blocksState->mode == ZLIB_BLOCK_DTREE) {
        stream->zfree(stream->opaque, blocksState->sub.trees.blens);
    }

    if (blocksState->mode == ZLIB_BLOCK_CODES) {
        Zlib_InflateCodesFree(blocksState->sub.decode.codes, stream);
        Zlib_InflateTreesFree(blocksState->sub.decode.td, stream);
        Zlib_InflateTreesFree(blocksState->sub.decode.tl, stream);
    }

    blocksState->mode = ZLIB_BLOCK_TYPE;
    blocksState->bitCount = 0;
    blocksState->bitBuffer = 0;
    blocksState->read = blocksState->write = blocksState->window;

    if (blocksState->checkFn != 0) {
        blocksState->check = blocksState->checkFn(0UL, 0, 0);
        stream->adler = blocksState->check;
    }
}

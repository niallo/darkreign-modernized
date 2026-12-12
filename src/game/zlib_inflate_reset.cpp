// GOG 2.1.0.46 DKREIGN.EXE decoded [0x198020, 0x1980bd) (157 bytes).
// Existing binding: _Zlib_InflateReset (zlib 1.0.4 inflate.c inflateReset, __cdecl).
//
// Resets an inflate stream: returns Z_STREAM_ERROR (-2) if stream or
// stream->state is null; otherwise zeroes totalIn, totalOut, and msg, sets
// state->mode to BLOCKS (7) if nowrap is non-zero or METHOD (0) otherwise,
// calls Zlib_InflateBlocksReset(state->blocks, stream, &unusedCheck), and
// returns Z_OK (0).
//
// Retail code at [0x198020, 0x1980bd) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

enum ZlibInflateStatus {
    ZLIB_OK = 0,
    ZLIB_STREAM_ERROR = -2
};

enum ZlibInflateMode {
    ZLIB_INFLATE_METHOD = 0,
    ZLIB_INFLATE_BLOCKS = 7
};

struct ZlibInflateBlocksState;
struct ZlibStream;

struct ZlibInflateInternalState {
    int mode;                        // +0x00
    unsigned char sub[8];            // +0x04..+0x0b
    int nowrap;                      // +0x0c
    unsigned int wbits;              // +0x10
    ZlibInflateBlocksState *blocks;  // +0x14
};

struct ZlibStream {
    unsigned char *nextIn;           // +0x00
    unsigned int availIn;            // +0x04
    unsigned long totalIn;           // +0x08
    unsigned char *nextOut;          // +0x0c
    unsigned int availOut;           // +0x10
    unsigned long totalOut;          // +0x14
    const char *msg;                 // +0x18
    ZlibInflateInternalState *state; // +0x1c
};

extern "C" void __cdecl Zlib_InflateBlocksReset(
    ZlibInflateBlocksState *blocksState,
    ZlibStream *stream,
    unsigned long *checkOut);

extern "C" int __cdecl Zlib_InflateReset(ZlibStream *stream) {
    unsigned long unusedCheck;

    if (stream == 0 || stream->state == 0) {
        return ZLIB_STREAM_ERROR;
    }

    stream->totalIn = stream->totalOut = 0;
    stream->msg = 0;
    stream->state->mode = stream->state->nowrap ? ZLIB_INFLATE_BLOCKS : ZLIB_INFLATE_METHOD;
    Zlib_InflateBlocksReset(stream->state->blocks, stream, &unusedCheck);
    return ZLIB_OK;
}

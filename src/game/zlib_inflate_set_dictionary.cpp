// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19d6c4, 0x19d704) (64 bytes).
// Provisional symbol: sub_19d6c4 (zlib infblock.c inflate_set_dictionary).
// Copies dictionary bytes into the inflate blocks sliding window and advances
// the window read and write pointers past the loaded dictionary.

#include <string.h>

// Layout view of zlib inflate_blocks_statef (offsets +0x24, +0x2c, +0x30
// directly observed in retail [0x19d6c4, 0x19d704)).
struct ZlibInflateBlocksState {
    unsigned char stateHeader[0x24];
    unsigned char *window;
    unsigned char *windowEnd;
    unsigned char *read;
    unsigned char *write;
};

extern "C" void __cdecl Zlib_InflateSetDictionary(
    ZlibInflateBlocksState *blocksState,
    const unsigned char *dictionary,
    unsigned int length) {
    memcpy(blocksState->window, dictionary, length);
    blocksState->read = blocksState->write = blocksState->window + length;
}

// Clean-room reconstruction of retail routine at RVA 0x196c23
// Extent: [0x196c23, 0x196cda) (183 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 flush_pending (deflate.c), compiled __cdecl.
// Existing binding: _zlib_flush_pending -> 0x00196c23.
// Callers include deflate_slow at RVA 0x197b00 (src/zlib_deflate_slow_197b00.cpp)
// and deflate at RVA 0x196981 / 0x196b33 / 0x196bb3.
// Leaf routine: no external calls or data references (inline rep movsb copy).

#include <string.h>

struct deflate_state;

struct z_stream_s {
    unsigned char *next_in;     // +0x00
    unsigned int avail_in;      // +0x04
    unsigned long total_in;     // +0x08
    unsigned char *next_out;    // +0x0c
    unsigned int avail_out;     // +0x10
    unsigned long total_out;    // +0x14
    char *msg;                  // +0x18
    deflate_state *state;       // +0x1c
};

struct deflate_state {
    z_stream_s *strm;           // +0x00
    int status;                 // +0x04
    unsigned char *pending_buf; // +0x08
    unsigned char *pending_out; // +0x0c
    int pending;                // +0x10
};

extern "C" void __cdecl zlib_flush_pending(z_stream_s *strm) {
    unsigned int len = strm->state->pending;

    if (len > strm->avail_out) {
        len = strm->avail_out;
    }
    if (len == 0) {
        return;
    }

    memcpy(strm->next_out, strm->state->pending_out, len);
    strm->next_out += len;
    strm->state->pending_out += len;
    strm->total_out += len;
    strm->avail_out -= len;
    strm->state->pending -= len;
    if (strm->state->pending == 0) {
        strm->state->pending_out = strm->state->pending_buf;
    }
}

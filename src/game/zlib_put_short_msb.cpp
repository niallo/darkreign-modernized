// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x196be8, 0x196c23) (59 bytes).
// Identified as zlib 1.0.4 putShortMSB(deflate_state *s, uInt b) in deflate.c (__cdecl).
// Existing config/bindings.json symbol: _zlib_put_short_msb.
// Callers in deflate at RVAs 0x196923, 0x196946, 0x19695e, 0x196b8f, 0x196ba7.
// Leaf routine: appends high byte (b >> 8) then low byte (b & 0xff) to s->pending_buf[s->pending++].
// Retail static zlib library was compiled unoptimized (/Od, 59 bytes), whereas vc42-squad uses /O2.

struct z_stream_s;

struct deflate_state {
    z_stream_s *strm;           // +0x00
    int status;                 // +0x04
    unsigned char *pending_buf; // +0x08
    unsigned char *pending_out; // +0x0c
    int pending;                // +0x10
};

extern "C" void __cdecl zlib_put_short_msb(deflate_state *s, unsigned int b) {
    s->pending_buf[s->pending++] = (unsigned char)(b >> 8);
    s->pending_buf[s->pending++] = (unsigned char)(b & 0xff);
}

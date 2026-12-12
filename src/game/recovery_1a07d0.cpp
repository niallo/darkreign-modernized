// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1a07d0, 40 retail bytes ([0x1a07d0, 0x1a07f8)).
// Provisional name provenance: provisional_sub_1a07d0. Thiscall on a counted
// string object { char *data (+0x00); ...; unsigned length (+0x08) }.
// Returns 1 when the buffer contains a space (0x20), otherwise 0.

struct CountedString {
    const char *data;      // +0x00
    unsigned reserved;     // +0x04 (unobserved by this function)
    unsigned length;       // +0x08
};

extern "C" int __fastcall CountedString_ContainsSpace(CountedString *self) {
    int found = 0;
    for (unsigned i = 0; i < self->length && !found; ++i) {
        if (self->data[i] == ' ') {
            found = 1;
        }
    }
    return found;
}

extern "C" {
unsigned __fastcall String_FindCharNoCase(const char *text,
                                          unsigned char targetChar,
                                          unsigned *occurrence);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x3fc80, 0x3fcc5), size 69 B.
// Queue symbol: provisional_sub_3fc80.
extern "C" unsigned __fastcall String_HasWildcard(const char *text) {
    unsigned count = 1;
    String_FindCharNoCase(text, '?', &count);
    unsigned hasWildcard = count;

    count = 1;
    String_FindCharNoCase(text, '*', &count);
    return hasWildcard | count;
}

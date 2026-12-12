// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x22140, 0x2217d) (61 bytes).
// Original source unit: ParseIt.c (or ParseIt.cpp).
// Existing config/bindings.json symbol: @ParseIt_FindMatchingBrace@12.
// Leaf __fastcall routine: scans `text` starting at `index` (up to `length`)
// with initial brace depth 1, incrementing on '{' and decrementing on '}',
// returning the index of the matching '}' or `length` if reached first.

extern "C" int __fastcall ParseIt_FindMatchingBrace(const char *text, int index, int length) {
    int depth = 1;
    int done = 0;
    while (!done) {
        if (index == length) {
            done = 1;
        } else {
            if (text[index] == '{') {
                depth++;
            }
            if (text[index] == '}') {
                depth--;
                if (depth == 0) {
                    done = 1;
                }
            }
        }
        if (!done) {
            index++;
        }
    }
    return index;
}

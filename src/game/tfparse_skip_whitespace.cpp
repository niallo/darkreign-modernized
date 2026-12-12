// Retail target: 0x46ed0 (189 bytes, [0x46ed0, 0x46f8d))
// Queue symbol: provisional_sub_46ed0
// Suggested source unit: src/tfparse.cpp (out-of-line Tfparse_SkipWhitespace)

#include <ctype.h>

struct TextReader {
    char name[0x104];
    unsigned size;
    unsigned char *buffer;
    unsigned char *last;
    int line;
    unsigned char *cursor;
    unsigned char atEnd;
    unsigned char inComment;
};

static inline unsigned char advance(TextReader *reader) {
    ++reader->cursor;
    if (reader->cursor > reader->last) {
        reader->atEnd = 1;
        --reader->cursor;
    }
    return *reader->cursor;
}

static inline int isTextSpace(const TextReader *reader) {
    int result;
    if (MB_CUR_MAX > 1)
        result = _isctype(*reader->cursor, _SPACE);
    else
        result = _pctype[*reader->cursor] & _SPACE;
    return result;
}

extern "C" void __fastcall Tfparse_SkipWhitespace(TextReader *reader) {
    while (!reader->atEnd) {
        if (!reader->inComment) {
            int space = isTextSpace(reader);
            if (!space && *reader->cursor != ';')
                break;
        }
        unsigned char current = *reader->cursor;
        if (current == '\n') {
            reader->inComment = 0;
            ++reader->line;
        } else if (current == ';') {
            reader->inComment = 1;
        }
        advance(reader);
    }
}

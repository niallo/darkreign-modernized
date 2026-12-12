// GOG 2.1.0.46 DKREIGN.EXE [0x1a04f0, 0x1a0606) (278 bytes body; 304 bytes
// full VC4.2 /GX COMDAT [0x1a04f0, 0x1a0620) including 26-byte EH handler/unwind)
// EditorString::operator=(const char *source)
// Mangled: ??4EditorString@@QAE?AU0@PBD@Z
//
// C-string assignment returning EditorString by value under VC4.2 /GX.
// Matches include/editor_string.h layout (text, capacity, length).
// Uses retail .data chunk-size global at RVA 0x212798 (initial value 16).
// Inline copy constructor is expanded on the return path.

#include <string.h>

extern "C" unsigned int g_editorStringChunkSize; // .data RVA 0x212798 (value 16)

struct EditorString {
    char *text;
    unsigned int capacity;
    unsigned int length;

    inline EditorString(const EditorString &other) {
        if (other.text != 0) {
            capacity = other.capacity;
            length = other.length;
            text = new char[capacity];
            memcpy(text, other.text, length + 1);
        } else {
            capacity = 0;
            length = 0;
            text = 0;
        }
    }

    ~EditorString();
    EditorString operator=(const char *source);
};

EditorString EditorString::operator=(const char *source) {
    if (source != 0) {
        length = strlen(source);
        capacity = ((length + 1 + g_editorStringChunkSize) / g_editorStringChunkSize) * g_editorStringChunkSize;
        char *newText = new char[capacity];
        memcpy(newText, source, length + 1);
        if (text != 0) {
            delete text;
        }
        text = newText;
    } else {
        length = 0;
        capacity = 0;
        if (text != 0) {
            delete text;
        }
        text = 0;
    }
    return *this;
}

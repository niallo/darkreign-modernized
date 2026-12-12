// GOG 2.1.0.46 DKREIGN.EXE [0x1a0380, 0x1a04d1) (337 bytes)
// EditorString::operator=(const EditorString &other)
// Mangled: ??4EditorString@@QAE?AU0@ABU0@@Z
//
// Copy-assignment returning EditorString by value under VC4.2 /GX.
// Matches include/editor_string.h layout (text, capacity, length).
// Inline copy constructor is expanded on both return paths.

#include <string.h>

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
    EditorString operator=(const EditorString &other);
};

EditorString EditorString::operator=(const EditorString &other) {
    if (capacity == other.capacity && length != 0) {
        length = other.length;
        if (text != other.text) {
            memcpy(text, other.text, length + 1);
        }
        return *this;
    }

    length = other.length;
    capacity = other.capacity;
    if (text != 0) {
        delete text;
    }
    if (capacity != 0) {
        text = new char[capacity];
        memcpy(text, other.text, length + 1);
    } else {
        text = 0;
    }
    return *this;
}

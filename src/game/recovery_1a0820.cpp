// Retail RVA: 0x1a0820 (26 bytes, [0x1a0820, 0x1a083a))
// Existing binding: ??1EditorString@@QAE@XZ
// Semantic role: Destructor for EditorString; frees owned buffer and clears pointer.

class EditorString {
public:
    char* buffer;

    ~EditorString();
};

EditorString::~EditorString() {
    if (this->buffer != 0) {
        delete this->buffer;
    }
    this->buffer = 0;
}

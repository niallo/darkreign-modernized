// Recovered from GOG 2.1.0.46 DKREIGN.EXE (decoded sha256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Unit: 0x1a0800 (30 B, [0x1a0800, 0x1a081e))
// Symbol: ?ReplaceSpacesWithUnderscores@EditorString@@QAEXXZ

struct EditorString {
    char *data;            // +0x00
    unsigned int capacity; // +0x04
    unsigned int length;   // +0x08

    void ReplaceSpacesWithUnderscores();
};

void EditorString::ReplaceSpacesWithUnderscores() {
    for (unsigned int i = 0; i < length; ++i) {
        if (data[i] == ' ') {
            data[i] = '_';
        }
    }
}

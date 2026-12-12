// Retail RVA: 0x1a4e40 (81 bytes, [0x1a4e40, 0x1a4e91))
// Provisional queue symbol: provisional_sub_1a4e40
// Semantic role: Saves an EditorConfig tree to disk using a 512-byte temporary write buffer.

#include "retail_strings.h"

#ifdef DR_PORT_NATIVE
typedef FILE _iobuf;
#else
struct _iobuf;
#endif
struct EditorConfigNode;

extern "C" {
#ifndef DR_PORT_NATIVE
__declspec(dllimport) _iobuf* __cdecl fopen(const char* path, const char* mode);
#endif
#ifndef DR_PORT_NATIVE
__declspec(dllimport) int __cdecl fclose(_iobuf* stream);
#endif
extern char g_editorConfigWriteMode[];
}

class EditorConfig {
public:
    int reserved0;
    EditorConfigNode* rootNode;
    int reserved8;
    int reservedC;
    const char* path;
    int reserved14;
    int reserved18;
    int reserved1C;
    int reserved20;
    char* writeBuffer;

    int WriteBlock(_iobuf* stream, EditorConfigNode* node, int depth);
    void Save(void);
};

void EditorConfig::Save(void) {
    _iobuf* stream = fopen(this->path, DR_STR(g_editorConfigWriteMode, "w"));
    this->writeBuffer = new char[0x200];
    this->WriteBlock(stream, this->rootNode, 0);
    delete this->writeBuffer;
    fclose(stream);
}

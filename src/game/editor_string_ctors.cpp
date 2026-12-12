// GOG 2.1.0.46 DKREIGN.EXE; recovered under pinned VC4.2.
#include <string.h>
#include "editor_string.h"

extern "C" unsigned int g_editorStringChunkSize;

// RVA [0x1a0280, 0x1a02f7) (119 B); queue ??0EditorString@@QAE@PBD@Z.
EditorString::EditorString(const char *source)
{
    if (source) {
        length = strlen(source);
        capacity = ((length + g_editorStringChunkSize + 1) / g_editorStringChunkSize) * g_editorStringChunkSize;
        text = (char *)::operator new(capacity);
        memcpy(text, source, length + 1);
    } else {
        length = capacity = 0;
        text = 0;
    }
}

// RVA [0x1a0300, 0x1a0379) (121 B); queue ??0EditorString@@QAE@ID@Z.
EditorString::EditorString(unsigned int count, char fill)
{
    if (count) {
        length = count;
        capacity = ((count + g_editorStringChunkSize + 1) / g_editorStringChunkSize) * g_editorStringChunkSize;
        text = (char *)::operator new(capacity);
        memset(text, fill, length);
        text[length] = 0;
    } else {
        length = capacity = 0;
        text = 0;
    }
}

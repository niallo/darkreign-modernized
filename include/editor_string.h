#ifndef DR_EDITOR_STRING_H
#define DR_EDITOR_STRING_H

// Canonical shared map-editor string container and formatter ABI
// for GOG 2.1.0.46 DKREIGN.EXE (Me.cpp / editor utilities).
//
// Verified retail entry points:
//   0x1a0280  ??0EditorString@@QAE@PBD@Z          EditorString(const char *)
//   0x1a0300  ??0EditorString@@QAE@ID@Z           EditorString(unsigned int, char)
//   0x1a0380  ??4EditorString@@QAE?AU0@ABU0@@Z    operator=(const EditorString &) (by-value return)
//   0x1a04f0  ??4EditorString@@QAE?AU0@PBD@Z      operator=(const char *) (by-value return)
//   0x1a0620  _MapEditor_ConfigureBuffer          variadic formatter (cdecl)
//   0x1a0820  ??1EditorString@@QAE@XZ             ~EditorString()

struct EditorString {
    char *text;
    unsigned int capacity;
    unsigned int length;

    EditorString();
    EditorString(const EditorString &other); // RVA 0x1a0220; owning copy
    EditorString(const char *source);
    EditorString(unsigned int count, char fill);
    ~EditorString();

    EditorString operator=(const EditorString &other);
    EditorString operator=(const char *source);
};

extern "C" void __cdecl MapEditor_ConfigureBuffer(
    EditorString *target,
    int flags,
    const char *format,
    ...
);

#endif

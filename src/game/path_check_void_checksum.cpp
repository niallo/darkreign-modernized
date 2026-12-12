#include "header_settings.h"

extern "C" int __fastcall Save_IsValidFile(const char *path) {
    SaveHeader header;
    return !readSaveMetadata(path, header) && !header.argument;
}

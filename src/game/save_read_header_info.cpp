#include "header_settings.h"

extern "C" int __fastcall Save_HasHeaderArgument(const char *path) {
    SaveHeader header;
    return !readSaveMetadata(path, header) && header.argument != 0;
}

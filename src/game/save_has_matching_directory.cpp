#include "header_settings.h"

extern "C" int __fastcall Save_HasMatchingDirectory(const char *path, unsigned directory) {
    SaveHeader header;
    if (readSaveMetadata(path, header)) return 0;
    return header.directory == directory ||
           (directory == 0 && header.directory == 2 &&
            header.settings.gameType == 0xee && !header.argument);
}

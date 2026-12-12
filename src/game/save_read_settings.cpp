#include "header_settings.h"

extern "C" {
SaveHeader g_saveHeader = {};

int __fastcall Save_ReadSettings(const char *path, SaveHeaderSettings *settings) {
    SaveHeader header;
    const int result = readSaveMetadata(path, header);
    if (!result) *settings = header.settings;
    return result;
}
}

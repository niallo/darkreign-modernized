#pragma once

static inline const char *saveTypeName(int tag) {
    return tag >= 0 && tag < 0x9a ? g_saveTypeDescriptors[tag].name : g_saveUnknownType;
}


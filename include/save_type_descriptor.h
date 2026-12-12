#pragma once

struct SaveTypeDescriptor {
    const char *name;
    unsigned size;
    unsigned counts[2];
};

extern "C" SaveTypeDescriptor g_saveTypeDescriptors[0x9a];

extern "C" void __fastcall Save_ResetTypeCounts();

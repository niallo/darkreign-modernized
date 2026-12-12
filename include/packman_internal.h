#pragma once

// Packman.c class table layout shared with its configuration reader.
struct PackArchive {
    int handle;
    int classHandle;
    PackArchive *next;
};

struct PackClassSlot {
    char name[32];
    int registered;
    PackArchive *archives;
};

extern "C" PackClassSlot g_packClassSlots[20];

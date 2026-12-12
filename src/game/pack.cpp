#include "pack.h"
#include "file_io.h"
#include <string.h>

#include "game_error.h"
#include "game_report.h"

#ifdef DR_NATIVE_ARCHIVE
#include <new>
#include <sys/stat.h>

static_assert(sizeof(PackDirectoryEntry) == 36);
#endif

struct OpenPack {
    OpenPack *next;
    int handle;
    char path[0x104];
    FILE *stream;
    int entryCount;
#ifdef DR_NATIVE_ARCHIVE
    PackDirectoryEntry *entries;
#else
    PackDirectoryEntry entries[1];
#endif
};

extern "C" {
OpenPack *g_openPacks = {};
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_packFindFileCondition[] = "pack";
extern const char g_packFindFileFile[] = "D:\\Dev\\Projects\\DarkReign\\Pack.c";
extern const char g_packUnknownHandleFile[] = "D:\\Dev\\Projects\\DarkReign\\Pack.c";
extern const char g_packUnknownHandleFormat[] = "no packfile opened with given handle %d";
extern const char g_packPathErrorFile[] = "D:\\Dev\\Projects\\DarkReign\\Pack.c";
extern const char g_packPathErrorFormat[] = "no packfile opened with given handle %d";
extern const char g_packEmptyPath[] = "";
extern const char g_packLocationErrorFile[] = "D:\\Dev\\Projects\\DarkReign\\Pack.c";
extern const char g_packLocationErrorFormat[] = "PackFileError : No entry %d/%d/%d";
extern const char g_packLocationHandleErrorFile[] = "D:\\Dev\\Projects\\DarkReign\\Pack.c";
extern const char g_packLocationHandleErrorFormat[] = "no packfile opened with given handle %d";
}

extern "C" {
extern int g_nextPackHandle;
extern const char g_packReadMode[] = "rb";
extern const char g_packNoIdFile[] = "D:\\Dev\\Projects\\DarkReign\\Pack.c";
extern const char g_packNoIdFormat[] = "file '%s' not a packfile : no id";
extern unsigned g_packSignature;
extern const char g_packBadIdFile[] = "D:\\Dev\\Projects\\DarkReign\\Pack.c";
extern const char g_packBadIdFormat[] = "file '%s' not a packfile : bad id";
extern const char g_packBadDirectoryFile[] = "D:\\Dev\\Projects\\DarkReign\\Pack.c";
extern const char g_packBadDirectoryFormat[] = "packfile '%s' has bad directory";
void *__fastcall Game_Allocate(unsigned size);
}

static inline void closePack(int archive) {
    OpenPack *previous = 0;
    OpenPack *pack = g_openPacks;
    while (pack) {
        if (pack->handle == archive) {
            if (previous)
                previous->next = pack->next;
            else
                g_openPacks = pack->next;
            fclose(pack->stream);
#ifdef DR_NATIVE_ARCHIVE
            delete[] pack->entries;
#endif
            Game_FreeSlot(&pack);
            return;
        }
        previous = pack;
        pack = pack->next;
    }
}

extern "C" {
extern int g_packInitialized;
extern const char g_packClosingFile[] = "D:\\Dev\\Projects\\DarkReign\\Pack.c";
extern const char g_packClosingFormat[] = "Pack_Done: closing open packfile '%s'";
}

#ifdef DR_NATIVE_ARCHIVE
static PackDirectoryEntry *readDirectory(FILE *stream, int *entryCount) {
    int32_t directoryOffset;
    struct stat status;
    if (fread(&directoryOffset, sizeof(directoryOffset), 1, stream) != 1 ||
        fread(entryCount, sizeof(*entryCount), 1, stream) != 1 ||
        fstat(fileno(stream), &status) != 0 || directoryOffset < 12 ||
        directoryOffset > status.st_size || *entryCount < 0 ||
        *entryCount > (status.st_size - directoryOffset) / static_cast<long>(sizeof(PackDirectoryEntry)) ||
        fseek(stream, directoryOffset, SEEK_SET) != 0)
        return nullptr;

    auto *entries = new (std::nothrow) PackDirectoryEntry[*entryCount];
    if (!entries)
        return nullptr;
    if (fread(entries, sizeof(*entries), *entryCount, stream) == static_cast<size_t>(*entryCount)) {
        int i = 0;
        for (; i < *entryCount; ++i) {
            const auto &entry = entries[i];
            if (!memchr(entry.name, '\0', sizeof(entry.name)) ||
                entry.offset < 0 || entry.offset > status.st_size ||
                entry.size > status.st_size - entry.offset)
                break;
        }
        if (i == *entryCount)
            return entries;
    }
    delete[] entries;
    return nullptr;
}
#endif

extern "C" int __fastcall Pack_Open(const char *path) {
    unsigned signature;
#ifndef DR_NATIVE_ARCHIVE
    dr_long32 directoryOffset;
#endif
    int entryCount;
    FILE *stream = Game_FOpen(path, g_packReadMode);
    if (!stream)
        return -1;

    if (fread(&signature, 1, sizeof(signature), stream) != sizeof(signature)) {
        g_reportFile = g_packNoIdFile;
        g_reportLine = 87;
#ifdef DR_NATIVE_ARCHIVE
        Game_Report(2, "missing archive signature in '%s' (expected BOTG)", path);
#else
        Game_Report(2, g_packNoIdFormat, path);
#endif
        fclose(stream);
        return -1;
    }

    if (signature != g_packSignature) {
        g_reportFile = g_packBadIdFile;
        g_reportLine = 96;
#ifdef DR_NATIVE_ARCHIVE
        Game_Report(2, "invalid archive signature in '%s' (expected BOTG)", path);
#else
        Game_Report(2, g_packBadIdFormat, path);
#endif
        fclose(stream);
        return -1;
    }

#ifdef DR_NATIVE_ARCHIVE
    PackDirectoryEntry *entries = readDirectory(stream, &entryCount);
    if (!entries) {
        fclose(stream);
        g_errorFile = g_packBadDirectoryFile;
        g_errorLine = 119;
        Game_Error(4, g_packBadDirectoryFormat, path);
        return -1;
    }
    OpenPack *pack = static_cast<OpenPack *>(Game_Allocate(sizeof(OpenPack)));
    if (!pack) {
        delete[] entries;
        fclose(stream);
        return -1;
    }
    pack->entries = entries;
#else
    fread(&directoryOffset, 1, sizeof(directoryOffset), stream);
    fread(&entryCount, 1, sizeof(entryCount), stream);
    const unsigned headerSize = sizeof(OpenPack) - sizeof(PackDirectoryEntry);
    OpenPack *pack = static_cast<OpenPack *>(Game_Allocate(headerSize + entryCount * sizeof(PackDirectoryEntry)));
#endif
    pack->next = g_openPacks;
    pack->handle = g_nextPackHandle++;
    String_CopyBounded(pack->path, path, sizeof(pack->path));
    pack->stream = stream;
    pack->entryCount = entryCount;
#ifndef DR_NATIVE_ARCHIVE
    fseek(stream, directoryOffset, SEEK_SET);
    unsigned count = fread(pack->entries, sizeof(PackDirectoryEntry), entryCount, stream);
    if (count != static_cast<unsigned>(entryCount)) {
        g_errorFile = g_packBadDirectoryFile;
        g_errorLine = 119;
        Game_Error(4, g_packBadDirectoryFormat, path);
    }
#endif
    g_openPacks = pack;
    return pack->handle;
}

static inline void closeAllPacks() {
    while (g_openPacks) {
        g_reportFile = g_packClosingFile;
        g_reportLine = 63;
        Game_Report(2, g_packClosingFormat, g_openPacks->path);
        closePack(g_openPacks->handle);
    }
}

extern "C" void __fastcall Pack_Initialize() {
    if (g_packInitialized)
        closeAllPacks();
    g_openPacks = 0;
    g_nextPackHandle = 0;
    g_packInitialized = 1;
}

extern "C" void __fastcall Pack_Shutdown() {
    closeAllPacks();
    g_packInitialized = 0;
}

extern "C" void __fastcall Pack_Close(int archive) {
    closePack(archive);
}

extern "C" const PackDirectoryEntry *__fastcall Pack_FindByLocation(int archive, long offset, unsigned size) {
    for (OpenPack *pack = g_openPacks; pack; pack = pack->next) {
        if (pack->handle == archive) {
            for (int i = 0; i < pack->entryCount; ++i) {
                if (pack->entries[i].offset == offset && pack->entries[i].size == size)
                    return &pack->entries[i];
            }
            g_errorFile = g_packLocationErrorFile;
            g_errorLine = 279;
            Game_Error(4, g_packLocationErrorFormat, archive, offset, size);
        }
    }
    g_errorFile = g_packLocationHandleErrorFile;
    g_errorLine = 284;
    Game_Error(4, g_packLocationHandleErrorFormat, archive);
    return 0;
}

static inline unsigned findInPack(OpenPack *pack, const char *name, PackFileInfo *file) {
    if (!pack)
        Game_Assert(176, g_packFindFileFile, g_packFindFileCondition);
    for (int i = 0; i < pack->entryCount; ++i) {
        if (_stricmp(pack->entries[i].name, name) == 0) {
            String_CopyBounded(file->name, pack->entries[i].name, sizeof(file->name));
            file->stream = pack->stream;
            file->offset = pack->entries[i].offset;
            file->size = pack->entries[i].size;
            fseek(file->stream, file->offset, SEEK_SET);
            return 1;
        }
    }
    return 0;
}

extern "C" unsigned __fastcall Pack_FindFileAnywhere(const char *name, PackFileInfo *file) {
    for (OpenPack *pack = g_openPacks; pack; pack = pack->next) {
        if (findInPack(pack, name, file))
            return 1;
    }
    return 0;
}

extern "C" unsigned __fastcall Pack_FindFile(int archive, const char *name, PackFileInfo *file) {
    OpenPack *pack;
    for (pack = g_openPacks; pack; pack = pack->next) {
        if (pack->handle == archive)
            return findInPack(pack, name, file);
    }
    g_errorFile = g_packUnknownHandleFile;
    g_errorLine = 237;
    Game_Error(4, g_packUnknownHandleFormat, archive);
    return 0;
}

extern "C" unsigned g_packSignature = static_cast<unsigned>('B') | ('O' << 8) | ('T' << 16) | ('G' << 24);

extern "C" const char *__fastcall Pack_GetPath(int archive) {
    for (OpenPack *pack = g_openPacks; pack; pack = pack->next) {
        if (pack->handle == archive)
            return pack->path;
    }
    g_errorFile = g_packPathErrorFile;
    g_errorLine = 256;
    Game_Error(4, g_packPathErrorFormat, archive);
    return g_packEmptyPath;
}

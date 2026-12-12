#include "pack.h"
#include "packman.h"
#include <string.h>

#include "game_report.h"

#include "packman_internal.h"

extern "C" {
PackClassSlot g_packClassSlots[20];
int g_packmanInitialized = 0;
void __fastcall Game_FreeSlot(void *slot);
char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity);

extern const char g_packBadHandleFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_packBadHandleFormat[] = "Bad pack class handle [%d]";
extern const char g_packInactiveFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_packInactiveFormat[] = "Class handle not registered [%d]";
extern const char g_packClassRegisteredFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_packClassRegisteredFormat[] = "Registered class [%s]";
extern const char g_packTooManyClassesFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_packTooManyClassesFormat[] = "Too many classes [%s]";
}

extern "C" unsigned __fastcall Packman_Initialize() {
    Pack_Initialize();
    for (int i = 0; i < 20; ++i) {
        g_packClassSlots[i].registered = 0;
        g_packClassSlots[i].name[0] = '\0';
        g_packClassSlots[i].archives = 0;
    }
    g_packmanInitialized = 1;
    return 1;
}

extern "C" void __fastcall Packman_Shutdown() {
    for (int i = 0; i < 20; ++i) {
        if (g_packClassSlots[i].registered) {
            PackArchive *archive = g_packClassSlots[i].archives;
            while (archive) {
                PackArchive *old = archive;
                archive = archive->next;
                Pack_Close(old->handle);
                Game_FreeSlot(&old);
            }
            g_packClassSlots[i].registered = 0;
        }
    }
    g_packmanInitialized = 0;
    Pack_Shutdown();
}

extern "C" unsigned __fastcall Packman_RegisterClass(const char *name, PackClass *packClass) {
    int index;
    for (index = 0; index < 20; ++index) {
        if (!g_packClassSlots[index].registered) {
            g_packClassSlots[index].registered = 1;
            g_packClassSlots[index].archives = 0;
            String_CopyBounded(g_packClassSlots[index].name, name, sizeof(g_packClassSlots[index].name));
            packClass->handle = index;
            g_reportFile = g_packClassRegisteredFile;
            g_reportLine = 145;
            Game_Report(8, g_packClassRegisteredFormat, name);
            return 1;
        }
    }
    g_reportFile = g_packTooManyClassesFile;
    g_reportLine = 149;
    Game_Report(1, g_packTooManyClassesFormat, name);
    return 0;
}

static inline const char *packBasename(const char *path) {
    const char *last = path + strlen(path);
    while (*last != '\\' && last > path)
        --last;
    if (*last == '\\')
        ++last;
    return last;
}

extern "C" {
extern const char g_pmDetachRangeFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmDetachRangeFormat[] = "Bad pack class handle [%d]";
extern const char g_pmDetachInactiveFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmDetachInactiveFormat[] = "Class handle not registered [%d]";
}

extern "C" unsigned __fastcall Packman_DetachClassArchives(const PackClass *packClass) {
    if (packClass->handle >= 0 && packClass->handle < 20) {
        if (!g_packClassSlots[packClass->handle].registered) {
            g_reportFile = g_pmDetachInactiveFile;
            g_reportLine = 280;
            Game_Report(1, g_pmDetachInactiveFormat, packClass->handle);
            return 0;
        }
        PackArchive *archive = g_packClassSlots[packClass->handle].archives;
        while (archive) {
            PackArchive *old = archive;
            archive = archive->next;
            Pack_Close(old->handle);
            Game_FreeSlot(&old);
        }
        g_packClassSlots[packClass->handle].archives = 0;
        return 1;
    }
    g_reportFile = g_pmDetachRangeFile;
    g_reportLine = 275;
    Game_Report(1, g_pmDetachRangeFormat, packClass->handle);
    return 0;
}

extern "C" unsigned __fastcall Packman_FindEntry(const char *path, const PackClass *packClass, PackEntry *entry) {
    if (packClass->handle >= 0 && packClass->handle < 20) {
        if (!g_packClassSlots[packClass->handle].registered) {
            g_reportFile = g_packInactiveFile;
            g_reportLine = 617;
            Game_Report(1, g_packInactiveFormat, packClass->handle);
            return 0;
        }

        const char *name = packBasename(path);
        PackArchive *archive = g_packClassSlots[packClass->handle].archives;
        PackFileInfo file;
        while (archive) {
            if (Pack_FindFile(archive->handle, name, &file)) {
                entry->archive = archive->handle;
                entry->stream = file.stream;
                entry->offset = file.offset;
                entry->size = file.size;
                return 1;
            }
            archive = archive->next;
        }
        return 0;
    }
    g_reportFile = g_packBadHandleFile;
    g_reportLine = 612;
    Game_Report(1, g_packBadHandleFormat, packClass->handle);
    return 0;
}

extern "C" {
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first, const char *second, const char *name, const char *extension);
extern char g_gameDirectory[];
extern char g_homeDirectory[];
extern char g_aiDirectory[];
extern const char *g_defaultTextDirectory;
extern const char g_pathGameToken[] = "$GAME";
extern const char g_pathHomeToken[] = "$HOME";
extern const char g_pathDefaultTextToken[] = "$DEFTXT";
extern const char g_pathAiToken[] = "$AIP";
extern const char g_pmUnknownExtra[] = "";
extern const char g_pmUnknownSecond[] = "";
extern const char g_pmUnknownFirst[] = "";
extern const char g_pmRelativeExtra[] = "";
extern const char g_pmRelativeSecond[] = "";
extern const char g_pmRelativeFirst[] = "";
}

extern "C" void __fastcall Packman_ResolveArchivePath(const char *root, const char *name, char *destination, unsigned capacity) {
    char translated[0x104];
    if (*name == '$') {
        if (_strnicmp(name, g_pathGameToken, 5) == 0) {
            strncpy(destination, g_gameDirectory, capacity);
            strncat(destination, name + 5, capacity);
            return;
        }
        if (_strnicmp(name, g_pathHomeToken, 5) == 0) {
            strncpy(destination, g_homeDirectory, 0x104);
            strncat(destination, name + 5, capacity);
            return;
        }
        if (_strnicmp(name, g_pathDefaultTextToken, 7) == 0) {
            strncpy(destination, g_defaultTextDirectory, 0x104);
            strncat(destination, name + 7, capacity);
            return;
        }
        if (_strnicmp(name, g_pathAiToken, 4) == 0) {
            strncpy(destination, g_aiDirectory, 0x104);
            strncat(destination, name + 4, capacity);
            return;
        }
        Path_JoinParts(translated, root, g_pmUnknownFirst, g_pmUnknownSecond, name, g_pmUnknownExtra);
        String_CopyBounded(destination, translated, capacity);
    } else {
        Path_JoinParts(translated, root, g_pmRelativeFirst, g_pmRelativeSecond, name, g_pmRelativeExtra);
        String_CopyBounded(destination, translated, capacity);
    }
}

struct PackmanFile {
    unsigned flags;
    FILE *stream;
    int archive;
    unsigned position;
    long offset;
    unsigned size;
    unsigned atEnd;
};

enum {
    PM_FILE_PACKED = 1,
    PM_FILE_LOOSE = 2
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
const char *__fastcall Pack_GetPath(int archive);
extern const char g_pmOpenBadHandleFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmOpenBadHandleFormat[] = "Bad pack class handle [%d]";
extern const char g_pmOpenInactiveFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmOpenInactiveFormat[] = "Class handle not registered [%d]";
extern const char g_pmOpenMode[] = "rb";
extern const char g_pmOpenMissingFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmOpenMissingFormat[] = "File not found [%s]";
extern const char g_pmGetArchivePathInvalidFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmGetArchivePathInvalidFormat[] = "Bad PMFILE handle";
}

extern "C" PackmanFile *__fastcall Packman_OpenFile(const char *path, const PackClass *packClass) {
    if (!packClass)
        return 0;
    if (packClass->handle >= 0 && packClass->handle < 20) {
        if (!g_packClassSlots[packClass->handle].registered) {
            g_reportFile = g_pmOpenInactiveFile;
            g_reportLine = 459;
            Game_Report(1, g_pmOpenInactiveFormat, packClass->handle);
            return 0;
        }
        const char *name = packBasename(path);
        PackArchive *archive = g_packClassSlots[packClass->handle].archives;
        PackFileInfo info;
        while (archive) {
            if (Pack_FindFile(archive->handle, name, &info)) {
                PackmanFile *file = static_cast<PackmanFile *>(Game_Allocate(sizeof(PackmanFile)));
                file->flags = PM_FILE_PACKED;
                file->stream = info.stream;
                file->archive = archive->handle;
                file->position = 0;
                file->offset = info.offset;
                file->size = info.size;
                file->atEnd = 0;
                return file;
            }
            archive = archive->next;
        }
        FILE *stream = fopen(path, g_pmOpenMode);
        if (stream) {
            PackmanFile *file = static_cast<PackmanFile *>(Game_Allocate(sizeof(PackmanFile)));
            file->flags = PM_FILE_LOOSE;
            file->stream = stream;
            return file;
        }
        g_reportFile = g_pmOpenMissingFile;
        g_reportLine = 510;
        Game_Report(8, g_pmOpenMissingFormat, path);
        return 0;
    }
    g_reportFile = g_pmOpenBadHandleFile;
    g_reportLine = 454;
    Game_Report(1, g_pmOpenBadHandleFormat, packClass->handle);
    return 0;
}

extern "C" void __fastcall Packman_CloseFile(PackmanFile *file) {
    if (file->flags & PM_FILE_PACKED) {
        Game_FreeSlot(&file);
        return;
    }
    if (file->flags & PM_FILE_LOOSE) {
        fclose(file->stream);
        Game_FreeSlot(&file);
    }
}

extern "C" unsigned __fastcall Packman_GetFileSize(PackmanFile *file) {
    if (file->flags & PM_FILE_PACKED)
        return file->size;
    if (file->flags & PM_FILE_LOOSE) {
        long original = ftell(file->stream);
        fseek(file->stream, 0, SEEK_END);
        long size = ftell(file->stream);
        fseek(file->stream, original, SEEK_SET);
        return size;
    }
    return file->flags;
}

extern "C" const char *__fastcall Packman_GetArchivePath(const PackmanFile *file) {
    if (!file) {
        g_reportFile = g_pmGetArchivePathInvalidFile;
        g_reportLine = 596;
        Game_Report(1, g_pmGetArchivePathInvalidFormat);
        return 0;
    }
    return Pack_GetPath(file->archive);
}

extern "C" unsigned __fastcall Packman_ReadEntry(void *destination, const PackEntry *entry) {
    if (!entry)
        return 0;
#ifdef DR_NATIVE_ARCHIVE
    if (fseek(entry->stream, entry->offset, SEEK_SET) != 0)
        return 0;
#else
    fseek(entry->stream, entry->offset, SEEK_SET);
#endif
    unsigned count = fread(destination, 1, entry->size, entry->stream);
    return entry->size == count;
}

extern "C" const PackDirectoryEntry *__fastcall Packman_GetDirectoryEntry(const PackEntry *entry) {
    return Pack_FindByLocation(entry->archive, entry->offset, entry->size);
}

extern "C" int __fastcall Pack_Open(const char *path);

extern "C" unsigned __fastcall Packman_OpenArchive(const char *path, int *archive) {
    *archive = Pack_Open(path);
    return *archive != -1;
}

extern "C" unsigned __fastcall Packman_CloseArchive(int archive) {
    Pack_Close(archive);
    return 1;
}

extern "C" unsigned __fastcall Packman_ReadArchiveMember(void *destination, unsigned capacity, const char *name, int archive) {
    PackFileInfo file;
    unsigned read = 0;
    if (Pack_FindFile(archive, name, &file)) {
        unsigned count = file.size < capacity ? file.size : capacity;
        read = fread(destination, 1, count, file.stream);
    }
    return read;
}

extern "C" {
extern const char g_pmLoadRangeFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmLoadRangeFormat[] = "Bad pack class handle [%d]";
extern const char g_pmLoadInactiveFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmLoadInactiveFormat[] = "Class handle not registered [%d]";
extern const char g_pmLoadSuccessFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmLoadSuccessFormat[] = "%s pack added [%s]";
extern const char g_pmLoadMissingFile[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pmLoadMissingFormat[] = "No Pack [%s]";
}

static inline const char *diagnosticPath(const char *path) {
#ifndef DR_NATIVE_ARCHIVE
    if (_strnicmp(g_gameDirectory, path, strlen(g_gameDirectory)) == 0)
        return path + strlen(g_gameDirectory) + 1;
#endif
    return path;
}

extern "C" unsigned __fastcall Packman_LoadArchive(const char *root, const char *name, const PackClass *packClass) {
#ifdef DR_NATIVE_ARCHIVE
    // The standalone verifier passes a native path without engine path tokens.
    const char *path = name;
#else
    char path[0x104];
#endif
    if (packClass->handle >= 0 && packClass->handle < 20) {
        if (!g_packClassSlots[packClass->handle].registered) {
            g_reportFile = g_pmLoadInactiveFile;
            g_reportLine = 236;
            Game_Report(1, g_pmLoadInactiveFormat, packClass->handle);
            return 0;
        }
#ifndef DR_NATIVE_ARCHIVE
        Packman_ResolveArchivePath(root, name, path, sizeof(path));
#endif
        int classHandle = packClass->handle;
        const char *className = g_packClassSlots[classHandle].name;
        int handle = Pack_Open(path);
        if (handle != -1) {
            PackArchive *record = static_cast<PackArchive *>(Game_Allocate(sizeof(PackArchive)));
#ifdef DR_NATIVE_ARCHIVE
            if (!record) {
                Pack_Close(handle);
                return 0;
            }
#endif
            record->handle = handle;
            record->classHandle = packClass->handle;
            record->next = g_packClassSlots[classHandle].archives;
            g_packClassSlots[classHandle].archives = record;
            g_reportFile = g_pmLoadSuccessFile;
            g_reportLine = 261;
            Game_Report(4, g_pmLoadSuccessFormat, className, diagnosticPath(path));
            return 1;
        }
        g_reportFile = g_pmLoadMissingFile;
        g_reportLine = 265;
        Game_Report(8, g_pmLoadMissingFormat, diagnosticPath(path));
        return 0;
    }
    g_reportFile = g_pmLoadRangeFile;
    g_reportLine = 231;
    Game_Report(1, g_pmLoadRangeFormat, packClass->handle);
    return 0;
}

// Provisional identity: decoded GOG 2.1.0.46 RVA 0x87640.
// ECX and EDX forwarded to the existing loader; the class name is stack passed.
extern "C" {
extern const char g_pm87640File[] = "D:\\Dev\\Projects\\DarkReign\\packman.c";
extern const char g_pm87640Format[] = "Pack class [%s] not registered";
}
extern "C" unsigned __fastcall Packman_LoadArchiveByClassName(
    const char *root, const char *name, const char *className) {
    const char *searchName = className;
    for (int i = 0; i < 20; ++i) {
        if (_stricmp(searchName, g_packClassSlots[i].name) == 0) {
            PackClass packClass;
            packClass.handle = i;
            return Packman_LoadArchive(root, name, &packClass);
        }
    }
    g_reportFile = g_pm87640File;
    g_reportLine = 423;
    Game_Report(2, g_pm87640Format, searchName);
    return 0;
}

// Independent recovery of GOG decoded RVA 0x873a0; names remain provisional.
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(
    const char *, const char *, const char *, char *, unsigned long, const char *);
unsigned __fastcall Packman_LoadConfig(const char *root, const char *name);
extern const char g_pmExecExtension[] = "";
extern const char g_pmExecSecond[] = "";
extern const char g_pmExecFirst[] = "";
extern const char g_pmExecDefault[] = "";
extern const char g_pmExecKey[] = "exec";
extern const char g_pmExecSection[] = "setup";
extern const char g_pmExecDelimiterFirst[] = ",";
extern const char g_pmExecDelimiterNext[] = ",";
}

extern "C" unsigned __fastcall Packman_ExecuteSetup(const char *root, const char *name) {
    char path[0x104];
    char commands[0x1000];
    Path_JoinParts(path, root, g_pmExecFirst, g_pmExecSecond, name, g_pmExecExtension);
    if ((int)GetPrivateProfileStringA(g_pmExecSection, g_pmExecKey, g_pmExecDefault,
                                     commands, sizeof(commands), path) > 0) {
        char *token = strtok(commands, g_pmExecDelimiterFirst);
        while (token) {
            Packman_ResolveArchivePath(root, token, path, sizeof(path));
            const char *directory = path;
            char *last = path + strlen(path);
            while (*last != '\\' && last > path)
                --last;
            if (*last == '\\') {
                *last = 0;
                ++last;
            } else {
                directory = root;
            }
            Packman_LoadConfig(directory, last);
            token = strtok(0, g_pmExecDelimiterNext);
        }
    }
    return 1;
}

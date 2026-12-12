#include <fcntl.h>
#include "win32_shims/io.h"
#include <stdarg.h>
#include <unistd.h>
#include "file_io.h"
#include "vfs.h"

extern "C" FILE *__fastcall Game_FOpen(const char *path, const char *mode) {
    return dr_vfs_fopen(path, mode);
}

extern "C" int __cdecl Game_OpenDescriptor(const char *path, int flags, ...) {
    if (!path) return -1;
    // Translate both POSIX O_* flags and hardcoded MSVC _O_* hex flags (e.g. 0x8000 = _O_BINARY).
    int posixFlags = _O_BINARY;
    int acc = flags & 3;
    if (acc == 1) posixFlags |= O_WRONLY;
    else if (acc == 2) posixFlags |= O_RDWR;
    else posixFlags |= O_RDONLY;

    bool wantWrite = (acc == 1 || acc == 2);
    if ((flags & _O_CREAT) || (flags & 0x0100)) {
        posixFlags |= O_CREAT;
        wantWrite = true;
    }
    if ((flags & _O_TRUNC) || (flags & 0x0200)) {
        posixFlags |= O_TRUNC;
        wantWrite = true;
    }
    if ((flags & _O_APPEND) || (flags & 0x0008)) {
        posixFlags |= O_APPEND;
        wantWrite = true;
    }

    std::string resolved = wantWrite ? dr_vfs_resolve_write(path) : dr_vfs_resolve_read(path);
    if (wantWrite) dr_vfs_ensure_parent_dirs(resolved);

    if (posixFlags & O_CREAT) {
        va_list arguments;
        va_start(arguments, flags);
        (void)va_arg(arguments, int);
        va_end(arguments);
        return open(resolved.c_str(), posixFlags, 0644);
    }
    return open(resolved.c_str(), posixFlags);
}

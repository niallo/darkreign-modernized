#include "port_compat.h"
#include "vfs.h"

#include <dirent.h>
#include <errno.h>
#include <filesystem>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>
#include <vector>

extern "C" {

#ifndef _WIN32
static const unsigned short g_dr_pctype_table[257] = {
    0, /* EOF (-1) */
    0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x68,0x28,0x28,0x28,0x28,0x20,0x20,
    0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,
    0x48,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,
    0x84,0x84,0x84,0x84,0x84,0x84,0x84,0x84,0x84,0x84,0x10,0x10,0x10,0x10,0x10,0x10,
    0x10,0x181,0x181,0x181,0x181,0x181,0x181,0x101,0x101,0x101,0x101,0x101,0x101,0x101,0x101,0x101,
    0x101,0x101,0x101,0x101,0x101,0x101,0x101,0x101,0x101,0x101,0x101,0x10,0x10,0x10,0x10,0x10,
    0x10,0x182,0x182,0x182,0x182,0x182,0x182,0x102,0x102,0x102,0x102,0x102,0x102,0x102,0x102,0x102,
    0x102,0x102,0x102,0x102,0x102,0x102,0x102,0x102,0x102,0x102,0x102,0x10,0x10,0x10,0x10,0x20,
};
const unsigned short *const _pctype = &g_dr_pctype_table[1];
#endif

char *dr_strlwr(char *s) {
    if (!s) {
        return NULL;
    }
    for (unsigned char *p = reinterpret_cast<unsigned char *>(s); *p; ++p) {
        *p = static_cast<unsigned char>(tolower(*p));
    }
    return s;
}

char *dr_strupr(char *s) {
    if (!s) {
        return NULL;
    }
    for (unsigned char *p = reinterpret_cast<unsigned char *>(s); *p; ++p) {
        *p = static_cast<unsigned char>(toupper(*p));
    }
    return s;
}

char *dr_itoa(int value, char *buf, int radix) {
    if (!buf || radix < 2 || radix > 36) {
        if (buf) {
            buf[0] = '\0';
        }
        return buf;
    }

    char tmp[64];
    int pos = 0;
    bool negative = (value < 0 && radix == 10);
    unsigned int uval = negative
        ? (0u - static_cast<unsigned int>(value))
        : static_cast<unsigned int>(value);

    do {
        unsigned int digit = uval % static_cast<unsigned int>(radix);
        tmp[pos++] = static_cast<char>(digit < 10 ? ('0' + digit) : ('a' + (digit - 10)));
        uval /= static_cast<unsigned int>(radix);
    } while (uval != 0);

    if (negative) {
        tmp[pos++] = '-';
    }

    int out = 0;
    while (pos > 0) {
        buf[out++] = tmp[--pos];
    }
    buf[out] = '\0';
    return buf;
}

void dr_splitpath(const char *path, char *drive, char *dir, char *fname, char *ext) {
    if (drive) drive[0] = '\0';
    if (dir)   dir[0] = '\0';
    if (fname) fname[0] = '\0';
    if (ext)   ext[0] = '\0';
    if (!path) return;

    const char *p = path;
    if (isalpha(static_cast<unsigned char>(p[0])) && p[1] == ':') {
        if (drive) {
            drive[0] = p[0];
            drive[1] = ':';
            drive[2] = '\0';
        }
        p += 2;
    }

    const char *last_sep = NULL;
    for (const char *q = p; *q; ++q) {
        if (*q == '/' || *q == '\\') {
            last_sep = q;
        }
    }

    const char *name_start = p;
    if (last_sep) {
        size_t dir_len = static_cast<size_t>((last_sep - p) + 1);
        if (dir) {
            if (dir_len >= _MAX_DIR) dir_len = _MAX_DIR - 1;
            memcpy(dir, p, dir_len);
            dir[dir_len] = '\0';
        }
        name_start = last_sep + 1;
    }

    const char *last_dot = strrchr(name_start, '.');
    size_t name_len = last_dot ? static_cast<size_t>(last_dot - name_start) : strlen(name_start);
    if (fname) {
        if (name_len >= _MAX_FNAME) name_len = _MAX_FNAME - 1;
        memcpy(fname, name_start, name_len);
        fname[name_len] = '\0';
    }
    if (ext && last_dot) {
        size_t ext_len = strlen(last_dot);
        if (ext_len >= _MAX_EXT) ext_len = _MAX_EXT - 1;
        memcpy(ext, last_dot, ext_len);
        ext[ext_len] = '\0';
    }
}

void dr_makepath(char *path, const char *drive, const char *dir, const char *fname, const char *ext) {
    if (!path) return;
    std::string out;

    if (drive && drive[0] != '\0') {
        out.push_back(drive[0]);
        out.push_back(':');
    }
    if (dir && dir[0] != '\0') {
        out.append(dir);
        char last = out.back();
        if (last != '/' && last != '\\') {
            out.push_back('/');
        }
    }
    if (fname && fname[0] != '\0') {
        out.append(fname);
    }
    if (ext && ext[0] != '\0') {
        if (ext[0] != '.') {
            out.push_back('.');
        }
        out.append(ext);
    }

    if (out.size() >= _MAX_PATH) {
        out.resize(_MAX_PATH - 1);
    }
    memcpy(path, out.c_str(), out.size() + 1);
}

// Legacy file searches use DOS wildcards, with ASCII case folding.
static bool matches_filename(const char *pattern, const char *name) {
    const char *star = nullptr, *retry = nullptr;
    while (*name) {
        if (*pattern == '*') {
            star = ++pattern;
            retry = name;
        } else if (*pattern == '?' || tolower((unsigned char)*pattern) == tolower((unsigned char)*name)) {
            ++pattern;
            ++name;
        } else if (star) {
            pattern = star;
            name = ++retry;
        } else {
            return false;
        }
    }
    while (*pattern == '*') ++pattern;
    return !*pattern;
}

struct DrFindHandle {
    std::vector<struct _finddata_t> entries;
    size_t index;
};

static void fill_finddata(const std::string &full_path, const char *name, struct _finddata_t *out) {
    memset(out, 0, sizeof(*out));
    strncpy(out->name, name, sizeof(out->name) - 1);
    out->name[sizeof(out->name) - 1] = '\0';

    struct stat st;
    if (stat(full_path.c_str(), &st) == 0) {
        out->attrib = S_ISDIR(st.st_mode) ? _A_SUBDIR : _A_NORMAL;
        if ((st.st_mode & S_IWUSR) == 0) {
            out->attrib |= _A_RDONLY;
        }
        out->time_create = st.st_ctime;
        out->time_access = st.st_atime;
        out->time_write  = st.st_mtime;
        out->size = st.st_size > 0 && static_cast<uint64_t>(st.st_size) > UINT32_MAX
            ? UINT32_MAX
            : static_cast<uint32_t>(st.st_size);
    }
}

intptr_t dr_findfirst(const char *filespec, struct _finddata_t *fileinfo) {
    if (!filespec || !fileinfo) {
        errno = EINVAL;
        return -1;
    }

    std::string norm = dr_vfs_normalize_separators(filespec);
    std::string dir_part = ".";
    std::string pattern = norm;

    size_t slash = norm.find_last_of('/');
    if (slash != std::string::npos) {
        dir_part = (slash == 0) ? "/" : norm.substr(0, slash);
        pattern = norm.substr(slash + 1);
    }

    std::string resolved_dir = dr_vfs_resolve_read(dir_part);
    DIR *dp = opendir(resolved_dir.c_str());
    if (!dp) {
        return -1;
    }

    DrFindHandle *h = new DrFindHandle();
    h->index = 0;

    struct dirent *de;
    while ((de = readdir(dp)) != NULL) {
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) {
            continue;
        }
        if (matches_filename(pattern.c_str(), de->d_name)) {
            std::string child = resolved_dir;
            if (!child.empty() && child.back() != '/') {
                child.push_back('/');
            }
            child.append(de->d_name);
            struct _finddata_t item;
            fill_finddata(child, de->d_name, &item);
            h->entries.push_back(item);
        }
    }
    closedir(dp);

    if (h->entries.empty()) {
        delete h;
        errno = ENOENT;
        return -1;
    }

    *fileinfo = h->entries[0];
    h->index = 1;
    return reinterpret_cast<intptr_t>(h);
}

int dr_findnext(intptr_t handle, struct _finddata_t *fileinfo) {
    if (handle == -1 || handle == 0 || !fileinfo) {
        errno = EINVAL;
        return -1;
    }
    DrFindHandle *h = reinterpret_cast<DrFindHandle *>(handle);
    if (h->index >= h->entries.size()) {
        errno = ENOENT;
        return -1;
    }
    *fileinfo = h->entries[h->index++];
    return 0;
}

int dr_findclose(intptr_t handle) {
    if (handle == -1 || handle == 0) {
        errno = EINVAL;
        return -1;
    }
    DrFindHandle *h = reinterpret_cast<DrFindHandle *>(handle);
    delete h;
    return 0;
}

int dr_access(const char *path, int mode) {
    if (!path) {
        errno = EINVAL;
        return -1;
    }
    std::string resolved = dr_vfs_resolve_read(path);
    return access(resolved.c_str(), mode);
}

int dr_unlink(const char *path) {
    if (!path) {
        errno = EINVAL;
        return -1;
    }
    std::string resolved = dr_vfs_resolve_write(path);
    return unlink(resolved.c_str());
}

int dr_mkdir(const char *path) {
    if (!path) {
        errno = EINVAL;
        return -1;
    }
    std::string resolved = dr_vfs_resolve_write(path);
    std::error_code ec;
    if (std::filesystem::create_directory(resolved, ec)) return 0;
    errno = ec ? ec.default_error_condition().value() : EEXIST;
    return -1;
}

int dr_rmdir(const char *path) {
    if (!path) {
        errno = EINVAL;
        return -1;
    }
    std::string resolved = dr_vfs_resolve_write(path);
    return rmdir(resolved.c_str());
}

} /* extern "C" */

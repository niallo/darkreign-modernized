#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "vfs.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <fcntl.h>
#include <mutex>
#include <chrono>
#include <thread>
#include <string>
#include <strings.h>
#if __has_include(<execinfo.h>)
#include <execinfo.h>
#endif
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

extern "C" {

static uint32_t g_lastWin32Error = 0;
int g_drTurboMode = 0;

uint32_t GetLastError(void) { return g_lastWin32Error; }

// Timing (process-relative ms starting at 1000 so signed 32-bit comparisons never wrap negative)
uint32_t timeGetTime(void) {
    if (g_drTurboMode) {
        static uint32_t s_turboMs = 1000;
        s_turboMs += 8;
        return s_turboMs;
    }
    using namespace std::chrono;
    static const auto start = steady_clock::now();
    return static_cast<uint32_t>(duration_cast<milliseconds>(steady_clock::now() - start).count()) + 1000;
}

int QueryPerformanceCounter(int64_t *counter) {
    if (!counter) return 0;
    using namespace std::chrono;
    *counter = duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
    return 1;
}

void Sleep(uint32_t ms) {
    if (!g_drTurboMode) std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

struct DrCritSec {
    std::recursive_mutex *mtx;
};

void InitializeCriticalSection(void *cs) {
    if (cs) static_cast<DrCritSec *>(cs)->mtx = new std::recursive_mutex;
}

void DeleteCriticalSection(void *cs) {
    if (!cs) return;
    auto *d = static_cast<DrCritSec *>(cs);
    delete d->mtx;
    d->mtx = nullptr;
}

void EnterCriticalSection(void *cs) {
    if (cs) static_cast<DrCritSec *>(cs)->mtx->lock();
}

void LeaveCriticalSection(void *cs) {
    if (cs) static_cast<DrCritSec *>(cs)->mtx->unlock();
}

// Handles / Files
struct DrWinHandle {
    int fd;
    size_t mapSize;
};

void *CreateFileA(const char *path, uint32_t access, uint32_t /*share*/, void * /*sec*/,
                  uint32_t disp, uint32_t /*flags*/, void * /*tmpl*/) {
    if (!path) return reinterpret_cast<void *>(static_cast<intptr_t>(-1));
    int oflags = O_RDONLY;
    bool write = (access & 0x40000000u) != 0;
    bool read = (access & 0x80000000u) != 0;
    if (read && write) oflags = O_RDWR;
    else if (write) oflags = O_WRONLY;
    if (disp == 2) oflags |= O_CREAT | O_TRUNC;      // CREATE_ALWAYS
    else if (disp == 1) oflags |= O_CREAT | O_EXCL;  // CREATE_NEW
    else if (disp == 4) oflags |= O_CREAT;           // OPEN_ALWAYS
    std::string resolved = write ? dr_vfs_resolve_write(path) : dr_vfs_resolve_read(path);
    if (write) dr_vfs_ensure_parent_dirs(resolved);
#ifdef O_BINARY
    oflags |= O_BINARY;
#endif
    int fd = open(resolved.c_str(), oflags, 0644);
    if (fd < 0) {
        g_lastWin32Error = 2;
        return reinterpret_cast<void *>(static_cast<intptr_t>(-1));
    }
    auto *h = static_cast<DrWinHandle *>(std::calloc(1, sizeof(DrWinHandle)));
    h->fd = fd;
    return h;
}

int CloseHandle(void *handle) {
    if (!handle || handle == reinterpret_cast<void *>(static_cast<intptr_t>(-1))) return 0;
    auto *h = static_cast<DrWinHandle *>(handle);
    if (h->fd >= 0) close(h->fd);
    std::free(h);
    return 1;
}

uint32_t GetFileSize(void *handle, uint32_t *highOut) {
    if (highOut) *highOut = 0;
    if (!handle || handle == reinterpret_cast<void *>(static_cast<intptr_t>(-1))) return 0xFFFFFFFFu;
    auto *h = static_cast<DrWinHandle *>(handle);
    struct stat st;
    if (fstat(h->fd, &st) != 0) return 0xFFFFFFFFu;
    return static_cast<uint32_t>(st.st_size);
}

int ReadFile(void *handle, void *buf, uint32_t nbytes, uint32_t *nread, void * /*ov*/) {
    if (nread) *nread = 0;
    if (!handle || handle == reinterpret_cast<void *>(static_cast<intptr_t>(-1))) return 0;
    auto *h = static_cast<DrWinHandle *>(handle);
    ssize_t r = read(h->fd, buf, nbytes);
    if (r < 0) return 0;
    if (nread) *nread = static_cast<uint32_t>(r);
    return 1;
}

int WriteFile(void *handle, const void *buf, uint32_t nbytes, uint32_t *nwritten, void * /*ov*/) {
    if (nwritten) *nwritten = 0;
    if (!handle || handle == reinterpret_cast<void *>(static_cast<intptr_t>(-1))) return 0;
    auto *h = static_cast<DrWinHandle *>(handle);
    ssize_t w = write(h->fd, buf, nbytes);
    if (w < 0) return 0;
    if (nwritten) *nwritten = static_cast<uint32_t>(w);
    return 1;
}

int DeleteFileA(const char *path) {
    return (path && dr_unlink(path) == 0) ? 1 : 0;
}

void *CreateFileMappingA(void *file, void * /*sec*/, uint32_t /*prot*/, uint32_t /*maxHi*/,
                         uint32_t /*maxLo*/, const char * /*name*/) {
    if (!file || file == reinterpret_cast<void *>(static_cast<intptr_t>(-1))) return nullptr;
    auto *fh = static_cast<DrWinHandle *>(file);
    auto *mh = static_cast<DrWinHandle *>(std::calloc(1, sizeof(DrWinHandle)));
    mh->fd = dup(fh->fd);
    return mh;
}

void *MapViewOfFile(void *mapHandle, uint32_t /*access*/, uint32_t /*offHi*/, uint32_t /*offLo*/, size_t bytes) {
    if (!mapHandle) return nullptr;
    auto *mh = static_cast<DrWinHandle *>(mapHandle);
    struct stat st;
    if (fstat(mh->fd, &st) != 0) return nullptr;
    size_t sz = bytes ? bytes : static_cast<size_t>(st.st_size);
    if (sz == 0) return nullptr;
    // Redwin only requests read-only snapshots. Keep the buffer alive
    // independently of both handles until UnmapViewOfFile.
    auto *data = static_cast<unsigned char *>(std::malloc(sz));
    if (!data) return nullptr;
    const auto previous = lseek(mh->fd, 0, SEEK_CUR);
    size_t done = 0;
    if (previous >= 0 && lseek(mh->fd, 0, SEEK_SET) >= 0) {
        while (done < sz) {
            auto n = read(mh->fd, data + done, std::min<size_t>(sz - done, 1048576));
            if (n <= 0) break;
            done += n;
        }
        lseek(mh->fd, previous, SEEK_SET);
    }
    if (done == sz) return data;
    std::free(data);
    return nullptr;
}

int UnmapViewOfFile(const void *addr) {
    std::free(const_cast<void *>(addr));
    return 1;
}

// Events / Threads / DLLs / INI / GUI stubs
void *CreateEventA(void *, int, int, const char *) {
    auto *h = static_cast<DrWinHandle *>(std::calloc(1, sizeof(DrWinHandle)));
    h->fd = -1;
    return h;
}
int SetEvent(void *) { return 1; }
uint32_t WaitForSingleObject(void *, uint32_t) { return 0; }
void *CreateThread(void *, size_t, void *, void *, uint32_t, uint32_t *) { return nullptr; }
void *LoadLibraryA(const char *) { return nullptr; }
int FreeLibrary(void *) { return 1; }
void *GetProcAddress(void *, const char *) { return nullptr; }
namespace {

struct DrWin32FindDataA {
    uint32_t dwFileAttributes;
    uint32_t ftCreationTimeLow;
    uint32_t ftCreationTimeHigh;
    uint32_t ftLastAccessTimeLow;
    uint32_t ftLastAccessTimeHigh;
    uint32_t ftLastWriteTimeLow;
    uint32_t ftLastWriteTimeHigh;
    uint32_t nFileSizeHigh;
    uint32_t nFileSizeLow;
    uint32_t dwReserved0;
    uint32_t dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

struct DrWin32FindHandle {
    struct Entry {
        std::string name;
        uint32_t attrs;
        uint64_t size;
    };
    std::vector<Entry> entries;
    size_t index = 0;
};

static bool dr_wildcard_match_ci(const char *pat, const char *str) {
    if (!pat || !str) return false;
    // Windows semantics: "*.*" matches all filenames (even without a dot).
    if (std::strcmp(pat, "*.*") == 0 || std::strcmp(pat, "*") == 0) {
        return true;
    }
    const char *p = pat;
    const char *s = str;
    const char *starP = nullptr;
    const char *starS = nullptr;
    while (*s) {
        if (*p == '*') {
            starP = p++;
            starS = s;
        } else if (*p == '?' ||
                   std::tolower(static_cast<unsigned char>(*p)) ==
                       std::tolower(static_cast<unsigned char>(*s))) {
            ++p;
            ++s;
        } else if (starP) {
            p = starP + 1;
            s = ++starS;
        } else {
            return false;
        }
    }
    while (*p == '*') ++p;
    return *p == '\0';
}

static void dr_fill_find_data(DrWin32FindDataA *out, const DrWin32FindHandle::Entry &e) {
    std::memset(out, 0, sizeof(*out));
    out->dwFileAttributes = e.attrs;
    out->nFileSizeHigh = static_cast<uint32_t>(e.size >> 32);
    out->nFileSizeLow = static_cast<uint32_t>(e.size & 0xffffffffu);
    std::snprintf(out->cFileName, sizeof(out->cFileName), "%s", e.name.c_str());
}

} // namespace

void *FindFirstFileA(const char *lpFileName, void *lpFindFileData) {
    if (!lpFileName || !lpFindFileData) {
        return reinterpret_cast<void *>(static_cast<intptr_t>(-1));
    }
    std::string raw(lpFileName);
    for (char &ch : raw) {
        if (ch == '\\') ch = '/';
    }
    std::string dirPart = ".";
    std::string patPart = raw;
    size_t slash = raw.find_last_of('/');
    if (slash != std::string::npos) {
        dirPart = raw.substr(0, slash);
        patPart = raw.substr(slash + 1);
    }
    if (dirPart.empty()) dirPart = ".";

    std::string resolvedDir = dr_vfs_resolve_read(dirPart.c_str());
    DIR *dp = opendir(resolvedDir.c_str());
    if (!dp) {
        g_lastWin32Error = 2; // ERROR_FILE_NOT_FOUND
        return reinterpret_cast<void *>(static_cast<intptr_t>(-1));
    }

    auto *fh = new DrWin32FindHandle();
    struct dirent *de;
    while ((de = readdir(dp)) != nullptr) {
        const char *name = de->d_name;
        if (std::strcmp(name, ".") == 0 || std::strcmp(name, "..") == 0) continue;
        if (!dr_wildcard_match_ci(patPart.c_str(), name)) continue;
        std::string fullPath = resolvedDir + "/" + name;
        struct stat st;
        uint32_t attrs = 0x80u; // FILE_ATTRIBUTE_NORMAL
        uint64_t fsize = 0;
        if (stat(fullPath.c_str(), &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                attrs = 0x10u; // FILE_ATTRIBUTE_DIRECTORY
            } else {
                fsize = static_cast<uint64_t>(st.st_size);
            }
        }
        fh->entries.push_back({name, attrs, fsize});
    }
    closedir(dp);

    if (fh->entries.empty()) {
        delete fh;
        g_lastWin32Error = 2;
        return reinterpret_cast<void *>(static_cast<intptr_t>(-1));
    }
    std::sort(fh->entries.begin(), fh->entries.end(),
              [](const DrWin32FindHandle::Entry &a, const DrWin32FindHandle::Entry &b) {
                  return strcasecmp(a.name.c_str(), b.name.c_str()) < 0;
              });
    dr_fill_find_data(static_cast<DrWin32FindDataA *>(lpFindFileData), fh->entries[0]);
    fh->index = 1;
    return fh;
}

int FindNextFileA(void *hFindFile, void *lpFindFileData) {
    if (!hFindFile || hFindFile == reinterpret_cast<void *>(static_cast<intptr_t>(-1)) || !lpFindFileData) {
        return 0;
    }
    auto *fh = static_cast<DrWin32FindHandle *>(hFindFile);
    if (fh->index >= fh->entries.size()) {
        g_lastWin32Error = 18; // ERROR_NO_MORE_FILES
        return 0;
    }
    dr_fill_find_data(static_cast<DrWin32FindDataA *>(lpFindFileData), fh->entries[fh->index++]);
    return 1;
}

int FindClose(void *hFindFile) {
    if (!hFindFile || hFindFile == reinterpret_cast<void *>(static_cast<intptr_t>(-1))) {
        return 0;
    }
    delete static_cast<DrWin32FindHandle *>(hFindFile);
    return 1;
}
int GetDiskFreeSpaceA(const char *, uint32_t *spc, uint32_t *bps, uint32_t *fc, uint32_t *tc) {
    if (spc) *spc = 8;
    if (bps) *bps = 512;
    if (fc) *fc = 1000000;
    if (tc) *tc = 2000000;
    return 1;
}
// Simple case-insensitive Windows .INI reader backed by VFS
static bool dr_read_ini_value(const char *file, const char *section, const char *key, std::string &outVal) {
    if (!file || !section || !key) return false;
    std::string resolved = dr_vfs_resolve_read(file);
    FILE *fp = std::fopen(resolved.c_str(), "rb");
    if (!fp) return false;
    bool inSection = false;
    char line[1024];
    while (std::fgets(line, sizeof(line), fp)) {
        // Trim leading/trailing whitespace & CR/LF
        char *p = line;
        while (*p == ' ' || *p == '\t') ++p;
        size_t len = std::strlen(p);
        while (len > 0 && (p[len - 1] == '\r' || p[len - 1] == '\n' || p[len - 1] == ' ' || p[len - 1] == '\t')) {
            p[--len] = '\0';
        }
        if (len == 0 || p[0] == ';' || p[0] == '#') continue;
        if (p[0] == '[') {
            char *end = std::strchr(p, ']');
            if (end) {
                *end = '\0';
                inSection = (strcasecmp(p + 1, section) == 0);
            }
            continue;
        }
        if (!inSection) continue;
        char *eq = std::strchr(p, '=');
        if (!eq) continue;
        *eq = '\0';
        char *kEnd = eq;
        while (kEnd > p && (kEnd[-1] == ' ' || kEnd[-1] == '\t')) *--kEnd = '\0';
        if (strcasecmp(p, key) == 0) {
            char *v = eq + 1;
            while (*v == ' ' || *v == '\t') ++v;
            outVal = v;
            std::fclose(fp);
            return true;
        }
    }
    std::fclose(fp);
    return false;
}

uint32_t GetPrivateProfileIntA(const char *sec, const char *key, int def, const char *file) {
    std::string val;
    if (dr_read_ini_value(file, sec, key, val)) {
        return static_cast<uint32_t>(std::strtol(val.c_str(), nullptr, 0));
    }
    return static_cast<uint32_t>(def);
}

uint32_t GetPrivateProfileStringA(const char *sec, const char *key, const char *def, char *out, uint32_t sz, const char *file) {
    if (!out || sz == 0) return 0;
    if (file && !sec) {
        // Win32 behavior: sec == NULL enumerates all [section] names, NUL-separated, double-NUL-terminated.
        std::string resolved = dr_vfs_resolve_read(file);
        FILE *fp = std::fopen(resolved.c_str(), "rb");
        if (!fp) {
            out[0] = '\0';
            if (sz > 1) out[1] = '\0';
            return 0;
        }
        uint32_t pos = 0;
        char line[1024];
        while (std::fgets(line, sizeof(line), fp)) {
            char *p = line;
            while (*p == ' ' || *p == '\t') ++p;
            if (p[0] == '[') {
                char *end = std::strchr(p, ']');
                if (end && end > p + 1) {
                    size_t slen = static_cast<size_t>(end - (p + 1));
                    if (pos + slen + 2 <= sz) {
                        std::memcpy(out + pos, p + 1, slen);
                        pos += static_cast<uint32_t>(slen);
                        out[pos++] = '\0';
                    }
                }
            }
        }
        std::fclose(fp);
        out[pos] = '\0';
        return pos;
    }
    if (file && sec && !key) {
        // Win32 behavior: key == NULL enumerates all key names in [sec], NUL-separated, double-NUL-terminated.
        std::string resolved = dr_vfs_resolve_read(file);
        FILE *fp = std::fopen(resolved.c_str(), "rb");
        if (!fp) {
            out[0] = '\0';
            if (sz > 1) out[1] = '\0';
            return 0;
        }
        bool inSection = false;
        uint32_t pos = 0;
        char line[1024];
        while (std::fgets(line, sizeof(line), fp)) {
            char *p = line;
            while (*p == ' ' || *p == '\t') ++p;
            size_t len = std::strlen(p);
            while (len > 0 && (p[len - 1] == '\r' || p[len - 1] == '\n' || p[len - 1] == ' ' || p[len - 1] == '\t')) {
                p[--len] = '\0';
            }
            if (len == 0 || p[0] == ';' || p[0] == '#') continue;
            if (p[0] == '[') {
                char *end = std::strchr(p, ']');
                if (end) {
                    *end = '\0';
                    inSection = (strcasecmp(p + 1, sec) == 0);
                }
                continue;
            }
            if (!inSection) continue;
            char *eq = std::strchr(p, '=');
            if (!eq) continue;
            *eq = '\0';
            char *kEnd = eq;
            while (kEnd > p && (kEnd[-1] == ' ' || kEnd[-1] == '\t')) *--kEnd = '\0';
            size_t klen = std::strlen(p);
            if (klen > 0 && pos + klen + 2 <= sz) {
                std::memcpy(out + pos, p, klen);
                pos += static_cast<uint32_t>(klen);
                out[pos++] = '\0';
            }
        }
        std::fclose(fp);
        out[pos] = '\0';
        return pos;
    }
    std::string val;
    const char *src = dr_read_ini_value(file, sec, key, val) ? val.c_str() : (def ? def : "");
    size_t n = std::strlen(src);
    if (n >= sz) n = sz - 1;
    std::memcpy(out, src, n);
    out[n] = '\0';
    return static_cast<uint32_t>(n);
}
int WritePrivateProfileStringA(const char *, const char *, const char *, const char *) { return 1; }
extern unsigned g_gameTick;
extern int g_runMode;
extern int g_tacticsWindowActive;
extern int g_tacticsMaxUpdatesPerFrame;
extern unsigned char slot_34f16f;
extern int g_igiCapturedZone;
extern int NetSession_IsActive(void);
extern int dr_platform_should_quit(void);
extern void dr_platform_poll_events(void);
unsigned g_drHeadlessMaxTicks = 0;

int PeekMessageA(void *lpMsg, void *, uint32_t, uint32_t, uint32_t) {
    static unsigned s_lastTick = 0xffffffffu;
    static unsigned s_calls = 0;
    ++s_calls;
    dr_platform_poll_events();
    if (g_drHeadlessMaxTicks > 0 && g_igiCapturedZone == 3) {
        g_igiCapturedZone = 0;
    }
    if (g_drHeadlessMaxTicks > 0 && g_runMode == 4 && !std::getenv("DR_TEST_OUTCOME_DIALOG")) {
        g_runMode = 3;
    }
    if (g_gameTick != s_lastTick) {
        s_lastTick = g_gameTick;
    }
    if (dr_platform_should_quit() || (g_drHeadlessMaxTicks > 0 && g_gameTick >= g_drHeadlessMaxTicks)) {
        if (lpMsg) {
            struct DrWinMsg {
                void *hwnd;
                uint32_t message;
                uintptr_t wParam;
                intptr_t lParam;
                uint32_t time;
                int32_t pt_x;
                int32_t pt_y;
            };
            DrWinMsg *m = static_cast<DrWinMsg *>(lpMsg);
            std::memset(m, 0, sizeof(*m));
            m->message = 0x0012u; // WM_QUIT
        }
        return 1;
    }
    return 0;
}
int TranslateMessage(const void *) { return 0; }
intptr_t DispatchMessageA(const void *) { return 0; }
int MessageBoxA(void *, const char *text, const char *caption, uint32_t) {
    std::fprintf(stderr, "[MessageBoxA] %s: %s\n", caption ? caption : "", text ? text : "");
#if __has_include(<execinfo.h>)
    void *bt[16];
    int n = backtrace(bt, 16);
    backtrace_symbols_fd(bt, n, 2);
#endif
    return 1;
}
int ShowCursor(int) { return 0; }
int ShowWindow(void *, int) { return 1; }

// MSVC CRT import thunk for _strcmpi
static int dr_strcmpi_impl(const char *a, const char *b) {
    return strcasecmp(a ? a : "", b ? b : "");
}
int (*_imp___strcmpi)(const char *, const char *) = dr_strcmpi_impl;

}  // extern "C"

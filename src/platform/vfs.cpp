#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "vfs.h"

#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>

#include <string>
#include <vector>

namespace {

std::string g_data_root;
std::string g_user_root;
bool g_user_root_set = false;

std::string default_user_root() {
    const char *home = getenv("HOME");
    if (home && home[0] != '\0') {
        return std::string(home) + "/Library/Application Support/DarkReign";
    }
    return ".";
}

std::string trim_trailing_slashes(std::string p) {
    while (p.size() > 1 && p.back() == '/') {
        p.pop_back();
    }
    return p;
}

std::vector<std::string> split_components(const std::string &path) {
    std::vector<std::string> parts;
    size_t i = 0;
    const size_t n = path.size();
    while (i < n) {
        while (i < n && path[i] == '/') {
            ++i;
        }
        size_t start = i;
        while (i < n && path[i] != '/') {
            ++i;
        }
        if (i > start) {
            std::string comp = path.substr(start, i - start);
            if (comp != ".") {
                parts.push_back(comp);
            }
        }
    }
    return parts;
}

bool path_exists(const std::string &path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

/*
 * Walk `rel` under `base` matching each path component case-insensitively.
 * Sets `found_exact` to true iff the full target exists on disk.
 */
std::string resolve_under_base(const std::string &base, const std::string &rel, bool *found_exact) {
    std::string cur = base.empty() ? "." : trim_trailing_slashes(base);
    std::vector<std::string> parts = split_components(rel);
    bool all_matched = path_exists(cur);

    for (size_t i = 0; i < parts.size(); ++i) {
        const std::string &want = parts[i];
        std::string direct = (cur == "/") ? ("/" + want) : (cur + "/" + want);

        if (all_matched && path_exists(direct)) {
            cur = direct;
            continue;
        }

        bool matched_this = false;
        if (all_matched) {
            DIR *dp = opendir(cur.c_str());
            if (dp) {
                struct dirent *de;
                while ((de = readdir(dp)) != NULL) {
                    if (strcasecmp(de->d_name, want.c_str()) == 0) {
                        cur = (cur == "/") ? ("/" + std::string(de->d_name))
                                           : (cur + "/" + std::string(de->d_name));
                        matched_this = true;
                        break;
                    }
                }
                closedir(dp);
            }
        }

        if (!matched_this) {
            all_matched = false;
            cur = direct;
        }
    }

    if (found_exact) {
        *found_exact = all_matched;
    }
    return cur;
}

bool make_dirs_recursive(const std::string &dir) {
    if (dir.empty() || dir == "/" || dir == ".") {
        return true;
    }
    struct stat st;
    if (stat(dir.c_str(), &st) == 0) {
        return S_ISDIR(st.st_mode);
    }

    size_t slash = dir.find_last_of('/');
    if (slash != std::string::npos && slash > 0) {
        if (!make_dirs_recursive(dir.substr(0, slash))) {
            return false;
        }
    }
    if (mkdir(dir.c_str(), 0755) == 0 || errno == EEXIST) {
        return true;
    }
    return false;
}

} /* namespace */

void dr_vfs_set_data_root(const std::string &path) {
    g_data_root = trim_trailing_slashes(dr_vfs_normalize_separators(path));
}

void dr_vfs_set_user_root(const std::string &path) {
    g_user_root = trim_trailing_slashes(dr_vfs_normalize_separators(path));
    g_user_root_set = !g_user_root.empty();
}

std::string dr_vfs_get_data_root() {
    return g_data_root.empty() ? "." : g_data_root;
}

std::string dr_vfs_get_user_root() {
    if (!g_user_root_set) {
        return default_user_root();
    }
    return g_user_root;
}

std::string dr_vfs_normalize_separators(const std::string &raw) {
    if (raw.empty()) {
        return std::string();
    }

    size_t start = 0;
    if (raw.size() >= 2 && isalpha(static_cast<unsigned char>(raw[0])) && raw[1] == ':') {
        start = 2;
    }

    std::string out;
    out.reserve(raw.size() - start);
    bool prev_slash = false;
    for (size_t i = start; i < raw.size(); ++i) {
        char c = (raw[i] == '\\') ? '/' : raw[i];
        if (c == '/') {
            if (!prev_slash) {
                out.push_back('/');
                prev_slash = true;
            }
        } else {
            out.push_back(c);
            prev_slash = false;
        }
    }
    return out;
}

std::string dr_vfs_resolve_read(const std::string &raw) {
    std::string norm = dr_vfs_normalize_separators(raw);
    if (norm.empty()) {
        return norm;
    }

    if (norm[0] == '/') {
        bool found = false;
        return resolve_under_base("/", norm, &found);
    }

    /* Check user_root first (if configured) so user configs/saves override data_root. */
    if (g_user_root_set) {
        bool found_user = false;
        std::string user_cand = resolve_under_base(g_user_root, norm, &found_user);
        if (found_user) {
            return user_cand;
        }
    }

    if (!g_data_root.empty()) {
        bool found_data = false;
        std::string data_cand = resolve_under_base(g_data_root, norm, &found_data);
        if (found_data) {
            return data_cand;
        }
        return data_cand;
    }

    bool found_cwd = false;
    return resolve_under_base(".", norm, &found_cwd);
}

std::string dr_vfs_resolve_write(const std::string &raw) {
    std::string norm = dr_vfs_normalize_separators(raw);
    if (norm.empty()) {
        return norm;
    }

    if (norm[0] == '/') {
        return norm;
    }

    std::string root = dr_vfs_get_user_root();
    bool found = false;
    return resolve_under_base(root, norm, &found);
}

bool dr_vfs_ensure_parent_dirs(const std::string &full_path) {
    size_t slash = full_path.find_last_of('/');
    if (slash == std::string::npos || slash == 0) {
        return true;
    }
    return make_dirs_recursive(full_path.substr(0, slash));
}

extern "C" FILE *dr_vfs_fopen(const char *path, const char *mode) {
    if (!path || !mode) {
        errno = EINVAL;
        return NULL;
    }
    bool is_write = (strchr(mode, 'w') != NULL || strchr(mode, 'a') != NULL || strchr(mode, '+') != NULL);
    std::string resolved = is_write ? dr_vfs_resolve_write(path) : dr_vfs_resolve_read(path);
    if (is_write) {
        dr_vfs_ensure_parent_dirs(resolved);
    }
    return fopen(resolved.c_str(), mode);
}

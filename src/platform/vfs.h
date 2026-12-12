#ifndef DR_PORT_VFS_H
#define DR_PORT_VFS_H

#include <stdio.h>

#ifdef __cplusplus
#include <string>

void        dr_vfs_set_data_root(const std::string &path);
void        dr_vfs_set_user_root(const std::string &path);
std::string dr_vfs_get_data_root();
std::string dr_vfs_get_user_root();

/* Convert backslashes to '/', preserve Windows drives and UNC prefixes. */
std::string dr_vfs_normalize_separators(const std::string &raw);

/*
 * Resolve a path for reading:
 *   - Absolute POSIX paths resolve case-insensitively from '/'.
 *   - Relative paths check user_root first (case-insensitive), then data_root
 *     (case-insensitive), falling back to data_root/normalized.
 */
std::string dr_vfs_resolve_read(const std::string &raw);

/*
 * Resolve a path for writing:
 *   - Paths escaping the profile or targeting managed assets return empty.
 *   - Relative paths route under user_root (preserving existing case-insensitive
 *     matches inside user_root so updates overwrite the same file).
 */
std::string dr_vfs_resolve_write(const std::string &raw);

bool dr_vfs_ensure_parent_dirs(const std::string &full_path);

extern "C" {
#endif

FILE *dr_vfs_fopen(const char *path, const char *mode);

#ifdef __cplusplus
}
#endif

#endif /* DR_PORT_VFS_H */

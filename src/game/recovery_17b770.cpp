#include "retail_strings.h"

extern "C" {

extern char g_saveDirectory[];    /* RVA 0x34e300 */
extern char g_saveEmptyExt[];     /* RVA 0x20d798 */
extern char g_saveEmptySubdir[];  /* RVA 0x20d79c */
extern char g_saveEmptyDrive[];   /* RVA 0x20d7a0 */

extern void __fastcall Path_JoinParts(
    char *outPath,
    const char *baseDir,
    const char *drivePart,
    const char *subdirPart,
    const char *namePart,
    const char *extPart); /* RVA 0x3f730 */

extern int __fastcall Save_HasMatchingDirectory(
    const char *path,
    int flags); /* RVA 0x8fdb0 */

/*
 * Retail RVA 0x17b770 (61 bytes), queue symbol provisional_sub_17b770.
 * Checks whether a named save slot directory exists under g_saveDirectory.
 */
int __fastcall Save_HasNamedSaveDirectory(const char *slotName) {
    char path[260];
    Path_JoinParts(
        path,
        g_saveDirectory,
        DR_STR(g_saveEmptyDrive, ""),
        DR_STR(g_saveEmptySubdir, ""),
        slotName,
        DR_STR(g_saveEmptyExt, ""));
    return Save_HasMatchingDirectory(path, 1);
}

} /* extern "C" */

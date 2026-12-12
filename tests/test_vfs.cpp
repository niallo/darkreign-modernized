#include "temp_dir.h"
#include "vfs.h"
#include "game_paths.h"
#include <fstream>

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>

static void write_text(const std::string &path, const char *text) {
    assert(dr_vfs_ensure_parent_dirs(path));
    FILE *fp = fopen(path.c_str(), "wb");
    assert(fp != NULL);
    fputs(text, fp);
    fclose(fp);
}

static std::string read_text(const std::string &path) {
    FILE *fp = fopen(path.c_str(), "rb");
    assert(fp != NULL);
    char buf[256];
    size_t n = fread(buf, 1, sizeof(buf) - 1, fp);
    fclose(fp);
    buf[n] = '\0';
    return std::string(buf);
}

int main() {
    /* 1. Separator normalization & Windows drive preservation */
    assert(dr_vfs_normalize_separators("dark\\shell\\SOUNDS.FTG") == "dark/shell/SOUNDS.FTG");
    assert(dr_vfs_normalize_separators("D:\\Dev\\\\Projects\\DarkReign\\TACTICS.CFG")
           == "D:/Dev/Projects/DarkReign/TACTICS.CFG");

    /* 2. Temporary read-only data root + separate writable user root */
    TempDir tempData, tempUser;
    auto data_root = tempData.path();
    auto user_root = tempUser.path();

    dr_vfs_set_data_root(data_root);
    dr_vfs_set_user_root(user_root);

    /* Populate mixed-case game data assets */
    std::string data_packman = std::string(data_root) + "/dark/PACKMAN.CFG";
    std::string data_packmnex = std::string(data_root) + "/dark/PackmnEx.cfg";
    std::string data_sprites = std::string(data_root) + "/dark/graphics/spriteEx.ftg";
    std::string data_cfg = std::string(data_root) + "/TACTICS.CFG";

    write_text(data_packman, "data_packman");
    write_text(data_packmnex, "data_packmnex");
    write_text(data_sprites, "data_sprites");
    write_text(data_cfg, "default_cfg");

    assert(dr_vfs_fopen(data_cfg.c_str(), "wb") == nullptr);
    assert(dr_vfs_fopen("../outside.txt", "wb") == nullptr);
    assert(dr_vfs_resolve_write("saves/../../escape").empty());
    assert(dr_vfs_normalize_separators("\\\\server\\share\\x") == "//server/share/x");
    assert(!resolveValidGameDataDir(data_root).empty());
    assert(resolveValidGameDataDir(user_root).empty());
    assert(isInsideGameData(data_root));
    assert(isInsideGameData(data_root + "/new/profile"));
    assert(!isInsideGameData(user_root));
    assert(saveDataDir(user_root, data_root));
    assert(loadSavedDataDir(user_root) == resolveValidGameDataDir(data_root));
    assert(!saveDataDir(user_root, user_root + "/missing"));
    assert(!saveDataDir(data_root + "/profile", data_root));
    assert(!std::filesystem::exists(data_root + "/profile"));
    assert(loadSavedDataDir(user_root) == resolveValidGameDataDir(data_root));
    const auto nested = user_root + "/APP";
    write_text(nested + "/tactics.cfg", "fixture");
    assert(resolveValidGameDataDir(user_root).empty());
    write_text(nested + "/DARK/PackMan.cfg", "fixture");
    assert(resolveValidGameDataDir(user_root) == resolveValidGameDataDir(nested));

    assert(saveDataDir(user_root, user_root));
    assert(loadSavedDataDir(user_root) == resolveValidGameDataDir(nested));
    std::filesystem::rename(nested, user_root + "/moved");
    assert(loadSavedDataDir(user_root).empty());
    assert(saveDataDir(user_root, user_root + "/moved"));
    assert(loadSavedDataDir(user_root) == resolveValidGameDataDir(user_root + "/moved"));

    /* 3. Case-insensitive + backslash lookup against data root */
    std::string r1 = dr_vfs_resolve_read("DARK\\packman.cfg");
    assert(read_text(r1) == "data_packman");

    std::string r2 = dr_vfs_resolve_read("dark\\PACKMNEX.CFG");
    assert(read_text(r2) == "data_packmnex");

    std::string r3 = dr_vfs_resolve_read("Dark\\Graphics\\SPRITEEX.FTG");
    assert(read_text(r3) == "data_sprites");

    /* 4. Writable user dir split: writes never touch data_root, and user overrides data on read */
    FILE *wf = dr_vfs_fopen("tactics.cfg", "wb");
    assert(wf != NULL);
    fputs("user_override_cfg", wf);
    fclose(wf);

    /* Data root untouched */
    assert(read_text(data_cfg) == "default_cfg");
    /* Subsequent read resolves to user_root override */
    FILE *rf = dr_vfs_fopen("TACTICS.CFG", "rb");
    assert(rf != NULL);
    char buf[64];
    size_t n = fread(buf, 1, sizeof(buf) - 1, rf);
    fclose(rf);
    buf[n] = '\0';
    assert(strcmp(buf, "user_override_cfg") == 0);

    /* Nested save file write creates parent dirs under user_root */
    FILE *sf = dr_vfs_fopen("saves\\slot01\\game.sav", "wb");
    assert(sf != NULL);
    fputs("save_payload", sf);
    fclose(sf);
    std::string save_read = dr_vfs_resolve_read("SAVES\\SLOT01\\GAME.SAV");
    assert(save_read.find(user_root) == 0);
    assert(read_text(save_read) == "save_payload");

    // A failed writer must leave the prior slot intact, even after writing
    // a partial replacement. A successful writer replaces it in place.
    assert(!replaceFileAtomically(save_read, [](const auto &temp) {
        write_text(temp.string(), "partial");
        return false;
    }));
    assert(read_text(save_read) == "save_payload");
    assert(replaceFileAtomically(save_read, [](const auto &temp) {
        write_text(temp.string(), "complete");
        return true;
    }));
    assert(read_text(save_read) == "complete");
    for (const auto &entry : std::filesystem::directory_iterator(user_root + "/saves/slot01"))
        assert(std::filesystem::equivalent(entry.path(), save_read));

    dr_vfs_set_data_root(user_root + "/moved");
    assert(dr_vfs_resolve_write("moved/tactics.cfg").empty());
    assert(!dr_vfs_resolve_write("save/test.sav").empty());

    printf("test_vfs: ALL PASSED\n");
    return 0;
}

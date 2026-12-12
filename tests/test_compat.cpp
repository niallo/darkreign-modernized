#include "port_compat.h"
#include "vfs.h"
#include "game_tables.h"
#include <bit>

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>

/* Verify DR_I386_SIZE_CHECK is a no-op under DR_PORT_LP64. */
struct Lp64Dummy {
    void *ptr;
    dr_long32 value;
};
DR_I386_SIZE_CHECK(Lp64DummyCheck, sizeof(Lp64Dummy) == 8);

/* Verify DR_STR expands directly to literal without needing an external symbol. */
static const char *test_dr_str() {
    return DR_STR(nonexistent_external_symbol_for_test, "hello_dark_reign");
}

/* Verify neutralized calling conventions compile cleanly. */
static int __fastcall fastcall_add(int a, int b) { return a + b; }
static int __stdcall stdcall_mul(int a, int b) { return a * b; }
static int __cdecl cdecl_sub(int a, int b) { return a - b; }

// Fingerprints cover all samples, including the sign of zero at the axes.
// Feed each value in little-endian order independently of the host.
static bool checkGameTables() {
    auto mix = [](uint32_t &hash, uint32_t value, int bytes) {
        for (int i = 0; i < bytes; ++i) {
            hash = (hash ^ (value & 255)) * 16777619u;
            value >>= 8;
        }
    };
    constexpr uint32_t seed = 2166136261u;
    uint32_t angles = seed, motion = seed;
    for (float value : g_directionCosTable)
        mix(angles, std::bit_cast<uint32_t>(value), 4);
    for (auto point : g_moveCurves) {
        mix(motion, point.x, 1);
        mix(motion, point.y, 1);
        mix(motion, point.heading, 1);
    }
    auto shadows = [&](const SpanGrid &grid, const auto &cells, uint32_t spans, uint32_t paths) {
        uint32_t indices = seed, values = seed;
        for (const auto &row : grid) {
            for (auto span : row) {
                mix(indices, span.start, 4);
                mix(indices, span.count, 4);
            }
        }
        for (auto cell : cells) mix(values, cell, 2);
        return indices == spans && values == paths;
    };
    return angles == 0x44192205 && motion == 0xf610208f &&
           shadows(g_fogShadowIndexTableA, g_fogShadowCellIndicesA, 0xd2d115a6, 0xab0988da) &&
           shadows(g_fogShadowIndexTableB, g_fogShadowCellIndicesB, 0x22f32658, 0x8ccbf84f);
}

int main() {
    if (!checkGameTables()) {
        fprintf(stderr, "Direction, movement or visibility table mismatch\n");
        return 1;
    }
    /* 1. dr_types.h widths on LP64 */
    assert(sizeof(dr_i8) == 1);
    assert(sizeof(dr_u8) == 1);
    assert(sizeof(dr_i16) == 2);
    assert(sizeof(dr_u16) == 2);
    assert(sizeof(dr_i32) == 4);
    assert(sizeof(dr_u32) == 4);
    assert(sizeof(dr_long32) == 4);
    assert(sizeof(dr_ulong32) == 4);
    assert(sizeof(dr_iptr) == sizeof(void *));
    assert(sizeof(dr_uptr) == sizeof(void *));

    /* 2. Calling conventions & DR_STR */
    assert(fastcall_add(3, 4) == 7);
    assert(stdcall_mul(3, 4) == 12);
    assert(cdecl_sub(9, 4) == 5);
    assert(strcmp(test_dr_str(), "hello_dark_reign") == 0);

    /* 3. Case-insensitive comparisons & in-place case conversion */
    assert(_stricmp("Packman.Cfg", "PACKMAN.CFG") == 0);
    assert(_strcmpi("Sprites.Ftg", "sprites.ftg") == 0);
    assert(_strnicmp("DarkReign", "DARKxxxx", 4) == 0);

    char buf[64];
    strcpy(buf, "AbC123_XyZ");
    assert(_strlwr(buf) == buf && strcmp(buf, "abc123_xyz") == 0);
    assert(_strupr(buf) == buf && strcmp(buf, "ABC123_XYZ") == 0);

    /* 4. _itoa */
    assert(strcmp(_itoa(0, buf, 10), "0") == 0);
    assert(strcmp(_itoa(-42, buf, 10), "-42") == 0);
    assert(strcmp(_itoa(255, buf, 16), "ff") == 0);
    assert(strcmp(_itoa(10, buf, 2), "1010") == 0);

    /* 5. _splitpath & _makepath */
    char drive[_MAX_DRIVE], dir[_MAX_DIR], fname[_MAX_FNAME], ext[_MAX_EXT], joined[_MAX_PATH];
    _splitpath("C:\\dark\\shell\\SOUNDS.FTG", drive, dir, fname, ext);
    assert(strcmp(drive, "C:") == 0);
    assert(strcmp(dir, "\\dark\\shell\\") == 0);
    assert(strcmp(fname, "SOUNDS") == 0);
    assert(strcmp(ext, ".FTG") == 0);

    _makepath(joined, "", "dark/shell", "SOUNDS", "FTG");
    assert(strcmp(joined, "dark/shell/SOUNDS.FTG") == 0);

    _makepath(joined, "D:", "\\dark\\maps\\", "M01F", ".MAP");
    assert(strcmp(joined, "D:\\dark\\maps\\M01F.MAP") == 0);

    /* 6. _findfirst / _findnext / _findclose with case-insensitive globbing */
    char tmpl[] = "/tmp/dr_compat_test_XXXXXX";
    char *tmp_dir = mkdtemp(tmpl);
    assert(tmp_dir != NULL);

    dr_vfs_set_data_root(tmp_dir);
    dr_vfs_set_user_root(tmp_dir);

    std::string f1 = std::string(tmp_dir) + "/PackmnEx.cfg";
    std::string f2 = std::string(tmp_dir) + "/PACKMAN.CFG";
    std::string f3 = std::string(tmp_dir) + "/notes.txt";
    for (const std::string &p : {f1, f2, f3}) {
        FILE *fp = fopen(p.c_str(), "wb");
        assert(fp != NULL);
        fputs("ok", fp);
        fclose(fp);
    }

    struct _finddata_t fd;
    intptr_t h = _findfirst("*.cfg", &fd);
    assert(h != -1);
    int cfg_count = 0;
    do {
        ++cfg_count;
        assert(fd.size == 2);
        assert((fd.attrib & _A_SUBDIR) == 0);
    } while (_findnext(h, &fd) == 0);
    assert(_findclose(h) == 0);
    assert(cfg_count == 2);

    assert(_access("packman.cfg", R_OK) == 0);
    assert(_mkdir("sub_dir") == 0);
    assert(_rmdir("sub_dir") == 0);
    assert(_unlink("notes.txt") == 0);
    assert(_access("notes.txt", F_OK) != 0);

    /* Cleanup temp fixtures */
    unlink(f1.c_str());
    unlink(f2.c_str());
    rmdir(tmp_dir);

    printf("test_compat: ALL PASSED\n");
    return 0;
}

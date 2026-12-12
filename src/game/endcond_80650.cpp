// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0x80650..0x80683 (51 bytes).
// Source unit: Endcond (queue symbol: sub_80650).
// Semantic name: Endcond_SetTeamPath (original symbol name unresolved).

extern "C" {
extern char *endcond_paths[9]; // RVA 0x317a90 (_endcond_paths)

void __fastcall Game_FreeSlot(void **slot);         // RVA 0x262e0
char * __fastcall Game_DuplicateString(const char *text); // RVA 0x262a0
}

extern "C" void __fastcall Endcond_SetTeamPath(int team, const char *path) {
    if (endcond_paths[team]) {
        Game_FreeSlot((void **)&endcond_paths[team]);
        endcond_paths[team] = 0;
    }
    if (path) {
        endcond_paths[team] = Game_DuplicateString(path);
    }
}

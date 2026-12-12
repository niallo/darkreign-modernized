// GOG 2.1.0.46 DKREIGN.EXE RVA [0x8b780, 0x8b7be) (62 bytes).
// Queue/legacy binding: @provisional_sub_8b780@12 (proposed rename: @Ai_SetTeamFsmSlotName@12).
// Sets FSM filename slot (0..2) for a team in the 9-entry AiFsmEntry table g_aiTeamFsms (RVA 0x30cae0).

struct AiFsmEntry {
    char *names[3];
    int activeSlot;
};

extern "C" {
AiFsmEntry g_aiTeamFsms[9] = {};
void __fastcall Game_FreeSlot(void *slot);
char *__fastcall Game_DuplicateString(const char *source);

void __fastcall Ai_SetTeamFsmSlotName(int team, int slot, const char *name) {
    char **entrySlot = &g_aiTeamFsms[team].names[slot];
    if (*entrySlot != 0) {
        Game_FreeSlot(entrySlot);
    }
    if (name != 0) {
        *entrySlot = Game_DuplicateString(name);
    } else {
        *entrySlot = 0;
    }
}
}

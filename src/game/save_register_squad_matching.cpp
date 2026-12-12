// Clean-room recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x80e40, 0x80e68) (40 bytes).
// Queue symbol: @Save_RegisterSquadMatching@4.
// Callers: Save_RegisterSquadMatchingSortList (0x8b983), Save_RegisterAi (0x8bba7),
// and Save_RegisterRecord (0x8d542, dispatch case 0x86 / SQUAD_MATCHING).
// Registers the three pointer slots of an AiSquadMatching record:
//   +0x00 primaryTarget   -> tag 0x29 (SQUAD)
//   +0x04 secondaryTarget -> tag 0x29 (SQUAD)
//   +0x08 teamMapGrid     -> tag 0x76 (TEAM_MAPGRID)

struct AiSquadMatching {
    void *primaryTarget;
    void *secondaryTarget;
    void *teamMapGrid;
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

extern "C" void __fastcall Save_RegisterSquadMatching(AiSquadMatching *match) {
    Save_RegisterPointer(&match->primaryTarget, match->primaryTarget, 0x29);
    Save_RegisterPointer(&match->secondaryTarget, match->secondaryTarget, 0x29);
    Save_RegisterPointer(&match->teamMapGrid, match->teamMapGrid, 0x76);
}

// Retail provenance: GOG 2.1.0.46 DKREIGN.EXE [0x1da50, 0x1dad4) (132 bytes).
// Queue symbol: @Provoke_HasTeamTriggerAtPos@16
// Compiler profile: vc42-squad

struct SquadMember;
struct MapgridBuildingView;

extern "C" {
SquadMember *__fastcall Mapgrid_FindUnitInRange(int classIndex, int team, int x, int y);
MapgridBuildingView *__fastcall Mapgrid_FindPrimaryBuildingInRange(int classIndex, int team, int x, int y);
MapgridBuildingView *__fastcall Mapgrid_FindSecondaryBuilding(int classIndex, int team, int x, int y);
}

extern "C" int __fastcall Provoke_HasTeamTriggerAtPos(
    int mask,
    int team,
    int x,
    int y) {
    int found = 0;
    int classIndex = 1;

    while (!found && mask) {
        if (mask & 1) {
            if (Mapgrid_FindUnitInRange(classIndex, team, x, y) ||
                Mapgrid_FindPrimaryBuildingInRange(classIndex, team, x, y) ||
                Mapgrid_FindSecondaryBuilding(classIndex, team, x, y)) {
                found = 1;
            }
        }
        mask >>= 1;
        ++classIndex;
    }

    return found;
}

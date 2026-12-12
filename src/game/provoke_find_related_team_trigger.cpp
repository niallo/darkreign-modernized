// Retail provenance: GOG 2.1.0.46 DKREIGN.EXE [0x1dae0, 0x1dbbe) (222 bytes).
// Queue symbol: @Provoke_FindRelatedTeamTriggerAtPos@20
// Compiler profile: vc42-squad

struct SquadMember;
struct MapgridBuildingView;

extern "C" {
int __fastcall Team_GetMutualRelationship(int first, int second);
SquadMember *__fastcall Mapgrid_FindUnitInRange(int classIndex, int team, int x, int y);
MapgridBuildingView *__fastcall Mapgrid_FindPrimaryBuildingInRange(int classIndex, int team, int x, int y);
MapgridBuildingView *__fastcall Mapgrid_FindSecondaryBuilding(int classIndex, int team, int x, int y);
}

extern "C" int __fastcall Provoke_FindRelatedTeamTriggerAtPos(
    int mask,
    int team,
    int relationship,
    int x,
    int y) {
    int found = 0;
    int resultTeam = -1;
    int otherTeam;

    for (otherTeam = 0; !found && otherTeam < 9; ++otherTeam) {
        if (otherTeam != team &&
            Team_GetMutualRelationship(team, otherTeam) == relationship) {
            int triggerFound = 0;
            int classIndex = 1;
            int remainingMask = mask;

            while (!triggerFound && remainingMask) {
                if (remainingMask & 1) {
                    if (Mapgrid_FindUnitInRange(classIndex, otherTeam, x, y) ||
                        Mapgrid_FindPrimaryBuildingInRange(classIndex, otherTeam, x, y) ||
                        Mapgrid_FindSecondaryBuilding(classIndex, otherTeam, x, y)) {
                        triggerFound = 1;
                    }
                }
                remainingMask >>= 1;
                ++classIndex;
            }

            if (triggerFound) {
                found = 1;
                resultTeam = otherTeam;
            }
        }
    }

    return resultTeam;
}

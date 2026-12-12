// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x3de0,0x3f25).
// Independent reconstruction; provisional field names, shared layouts read-only.
#include "unit.h"
#include "unit_type.h"
#include "squad.h"
extern "C" {
int __fastcall Random_NextLevelSeeded(int limit);
int __fastcall Unit_SharesRegion(SquadMember *, int, int);
extern int g_mapWidth, g_mapHeight;
}
static inline int decoy(UnitType *type) {
    #ifdef DR_PORT_LP64
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(type) + 3496);
#else
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(type) + 0xd98);
#endif
}
static inline short targetCoordinate(SquadPartner *target, int offset) {
    return *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(target) + offset);
}
extern "C" int __fastcall SquadMember_IsEligible(
    SquadMember *member, SquadPartner *target, int *flyers, int *ground) {
    if (member->order == 14) return 0;
    if (member->order == 13) return 0;
    *flyers = SquadMember_CanShootFlyers(member);
    *ground = SquadMember_CanShootGround(member);
    if (!*flyers && target->assignedAirWeight < target->desiredAirWeight &&
        !*ground && !(member->type->flags & 0x10281) &&
        decoy(member->type) != 1 && !(member->type->flags & 0x4400000) &&
        target->assignedGroundWeight < target->desiredGroundWeight)
        return 0;
    if (!*flyers && !*ground && !(member->type->flags & 0x4410281) &&
        decoy(member->type) != 1)
        return 0;
    for (int attempt = 0; attempt < 3; ++attempt) {
        int x = Random_NextLevelSeeded(8) + targetCoordinate(target, 0x44) * 8;
        int y = Random_NextLevelSeeded(8) + targetCoordinate(target, 0x46) * 8;
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x >= g_mapWidth) x = g_mapWidth - 1;
        if (y >= g_mapHeight) y = g_mapHeight - 1;
        if (Unit_SharesRegion(member, x, y)) return 1;
    }
    return 0;
}

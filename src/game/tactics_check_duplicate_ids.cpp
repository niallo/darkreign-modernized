#include "unit.h"
#include "unit_type.h"
#include "building_id.h"
#include "game_report.h"
#include "game_error.h"

struct UnitTeamIterator { unsigned storage[16]; };
struct BuildTeamIterator { unsigned storage[16]; };
union Iterator {
    UnitTeamIterator unit;
    BuildTeamIterator building;
};

extern "C" {
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *);
SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *, int, int);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *);
}

extern "C" char unitPairFile[];
extern "C" char unitPairMessage[];
extern "C" char firstActiveFile[];
extern "C" char firstActiveMessage[];
extern "C" char firstAssociateFile[];
extern "C" char firstAssociateMessage[];
extern "C" char secondActiveFile[];
extern "C" char secondActiveMessage[];
extern "C" char secondAssociateFile[];
extern "C" char secondAssociateMessage[];
extern "C" char mixedPairFile[];
extern "C" char mixedPairMessage[];
extern "C" char mixedActiveFile[];
extern "C" char mixedActiveMessage[];
extern "C" char mixedAssociateFile[];
extern "C" char mixedAssociateMessage[];
extern "C" char buildingPairFile[];
extern "C" char buildingPairMessage[];
extern "C" char scenarioErrorFile[];
extern "C" char scenarioErrorMessage[];

static inline void reportLocation(const char *path, int line) {
    g_reportFile = path;
    g_reportLine = line;
}

static inline void reportBuilding(SquadMember *unit, int offset,
                                  const char *path, int line, const char *message) {
    BuildId *ref = reinterpret_cast<BuildId *>(reinterpret_cast<char *>(unit) + offset);
    Building *building = BuildId_Get(ref);
    if (building) {
        reportLocation(path, line);
        const char *type = *reinterpret_cast<const char *const *>(building->unknown00);
        Game_Report(1, message, unit->type->symbol, type + 0xc8, building->id);
    }
}

extern "C" void __fastcall provisional_sub_11780() {
    unsigned char duplicates = 0;
    Iterator outer, inner;
    UnitTeamIterator_StartAll(&outer.unit);
    Building *building, *otherBuilding;
    SquadMember *unit;
    while ((unit = UnitTeamIterator_Next(&outer.unit)) != 0) {
        inner = outer;
        SquadMember *other;
        while ((other = UnitTeamIterator_Next(&inner.unit)) != 0) {
            if (other != unit && other->id == unit->id) {
                duplicates = 1;
                reportLocation(unitPairFile, 3453);
                Game_Report(1, unitPairMessage, unit->id);
                reportBuilding(unit, 0x170, firstActiveFile, 3457, firstActiveMessage);
                reportBuilding(unit, 0x168, firstAssociateFile, 3462, firstAssociateMessage);
                reportBuilding(other, 0x170, secondActiveFile, 3467, secondActiveMessage);
                reportBuilding(other, 0x168, secondAssociateFile, 3472, secondAssociateMessage);
            }
        }

        BuildTeamIterator_Start(&inner.building, 0, 7);
        while ((building = BuildTeamIterator_Next(&inner.building)) != 0) {
            if (building->id == unit->id) {
                g_reportLine = 3484;
                g_reportFile = mixedPairFile;
                duplicates = 1;
                Game_Report(1, mixedPairMessage, unit->id);
                reportBuilding(unit, 0x170, mixedActiveFile, 3488, mixedActiveMessage);
                reportBuilding(unit, 0x168, mixedAssociateFile, 3493, mixedAssociateMessage);
            }
        }
    }

    BuildTeamIterator_Start(&outer.building, 0, 7);
    while ((building = BuildTeamIterator_Next(&outer.building)) != 0) {
        inner = outer;
        while ((otherBuilding = BuildTeamIterator_Next(&inner.building)) != 0) {
            if (otherBuilding != building && otherBuilding->id == building->id) {
                duplicates = 1;
                reportLocation(buildingPairFile, 3512);
                Game_Report(1, buildingPairMessage, building->id);
            }
        }
    }

    if (duplicates) {
        g_errorFile = scenarioErrorFile;
        g_errorLine = 3519;
        Game_Error(4, scenarioErrorMessage);
    }
}

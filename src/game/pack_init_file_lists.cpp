// GOG 2.1.0.46 DKREIGN.EXE [0x18e7f0, 0x18eb66) (886 bytes).
// Provisional inventory symbol: provisional_sub_18e7f0 (ActivLink\Net.c).
// Source path evidence: sibling routines in ActivLink\Net.c (0x18d6b0, 0x18e500, 0x18e7a0).
// Iterates through file/build CRC mismatches between an active player slot's sync record
// in g_netSlotSyncRecords (0x3130b8) and the local console slot's sync record, advancing
// g_netSlotSyncMismatchCursor[slot] (0x312f78) and returning the next mismatching label
// string or NULL when all checked fields match or have already been reported.

#include <string.h>
#include "retail_strings.h"

namespace {
struct NetSlotCrcRecord {
    unsigned long deftxtAnimate;
    unsigned long deftxtBuild;
    unsigned long deftxtDamage;
    unsigned long deftxtGeneral;
    unsigned long deftxtOverlay;
    unsigned long deftxtOvleff;
    unsigned long deftxtTrneff;
    unsigned long deftxtUnits;
    unsigned long deftxtWeapon;
    unsigned long deftxtexAnimate;
    unsigned long deftxtexBuild;
    unsigned long deftxtexDamage;
    unsigned long deftxtexGeneral;
    unsigned long deftxtexOverlay;
    unsigned long deftxtexOvleff;
    unsigned long deftxtexTrneff;
    unsigned long deftxtexUnits;
    unsigned long deftxtexWeapon;
    unsigned long aipHeader;
    unsigned long aipFsm;
    unsigned long aipScript;
    unsigned long scenarioHeader;
    unsigned long scenarioFsm;
    unsigned long scenarioAip;
    unsigned long scenarioEnd;
    unsigned long scenarioMap;
    unsigned long scenarioScn;
    unsigned long scenarioMm;
    unsigned long scenarioBrf;
    unsigned long scenarioTxt;
    unsigned long scenarioExtra;
    unsigned long auxiliaryCrc;
    unsigned long buildString;
};
} // namespace

extern "C" {
int __fastcall NetSlot_IsPlayer(int slot); // 0x18ff00
int __fastcall NetSlot_GetConsoleSlot();   // 0x190300

extern int g_netSlotSyncMismatchCursor[8];      // 0x312f78
extern NetSlotCrcRecord g_netSlotSyncRecords[8]; // 0x3130b8

extern const char g_netSlotMismatchDeftxtAnimate[];  // 0x210654: "deftxt\\animate.txt"
extern const char g_netSlotMismatchDeftxtBuild[];    // 0x210640: "deftxt\\build.txt"
extern const char g_netSlotMismatchDeftxtDamage[];   // 0x21062c: "deftxt\\damage.txt"
extern const char g_netSlotMismatchDeftxtGeneral[];  // 0x210618: "deftxt\\general.txt"
extern const char g_netSlotMismatchDeftxtOverlay[];  // 0x210604: "deftxt\\overlay.txt"
extern const char g_netSlotMismatchDeftxtOvleff[];   // 0x2105f0: "deftxt\\ovleff.txt"
extern const char g_netSlotMismatchDeftxtTrneff[];   // 0x2105dc: "deftxt\\trneff.txt"
extern const char g_netSlotMismatchDeftxtUnits[];    // 0x2105c8: "deftxt\\units.txt"
extern const char g_netSlotMismatchDeftxtWeapon[];   // 0x2105b4: "deftxt\\weapon.txt"
extern const char g_netSlotMismatchAipHeader[];      // 0x2105ac: "aip\\*.h"
extern const char g_netSlotMismatchAipFsm[];         // 0x2105a0: "aip\\*.fsm"
extern const char g_netSlotMismatchAipScript[];      // 0x210594: "aip\\*.aip"
extern const char g_netSlotMismatchScenarioHeader[]; // 0x210584: "scenario\\*.h"
extern const char g_netSlotMismatchScenarioFsm[];    // 0x210574: "scenario\\*.fsm"
extern const char g_netSlotMismatchScenarioAip[];    // 0x210564: "scenario\\*.aip"
extern const char g_netSlotMismatchScenarioEnd[];    // 0x210554: "scenario\\*.end"
extern const char g_netSlotMismatchScenarioMap[];    // 0x210544: "scenario\\*.map"
extern const char g_netSlotMismatchScenarioScn[];    // 0x210534: "scenario\\*.scn"
extern const char g_netSlotMismatchScenarioMm[];     // 0x210524: "scenario\\*.mm"
extern const char g_netSlotMismatchScenarioBrf[];    // 0x210514: "scenario\\*.brf"
extern const char g_netSlotMismatchScenarioTxt[];    // 0x210504: "scenario\\*.txt"
extern const char g_netSlotMismatchExec[];           // 0x2104fc: "Exec"
}

extern "C" const char *__fastcall NetSlot_GetNextSyncMismatchName(int slot) {
    if (!NetSlot_IsPlayer(slot)) {
        return 0;
    }

    const NetSlotCrcRecord *localRecord = &g_netSlotSyncRecords[NetSlot_GetConsoleSlot()];
    const NetSlotCrcRecord *remoteRecord = &g_netSlotSyncRecords[slot];

    if (memcmp(localRecord, remoteRecord, sizeof(NetSlotCrcRecord)) == 0) {
        return 0;
    }

    int cursor = g_netSlotSyncMismatchCursor[slot];

    if (cursor < 1 && localRecord->deftxtAnimate != remoteRecord->deftxtAnimate) {
        g_netSlotSyncMismatchCursor[slot] = 1;
        return DR_STR(g_netSlotMismatchDeftxtAnimate, "deftxt\\animate.txt");
    }
    if (cursor < 2 && localRecord->deftxtBuild != remoteRecord->deftxtBuild) {
        g_netSlotSyncMismatchCursor[slot] = 2;
        return DR_STR(g_netSlotMismatchDeftxtBuild, "deftxt\\build.txt");
    }
    if (cursor < 3 && localRecord->deftxtDamage != remoteRecord->deftxtDamage) {
        g_netSlotSyncMismatchCursor[slot] = 3;
        return DR_STR(g_netSlotMismatchDeftxtDamage, "deftxt\\damage.txt");
    }
    if (cursor < 4 && localRecord->deftxtGeneral != remoteRecord->deftxtGeneral) {
        g_netSlotSyncMismatchCursor[slot] = 4;
        return DR_STR(g_netSlotMismatchDeftxtGeneral, "deftxt\\general.txt");
    }
    if (cursor < 5 && localRecord->deftxtOverlay != remoteRecord->deftxtOverlay) {
        g_netSlotSyncMismatchCursor[slot] = 5;
        return DR_STR(g_netSlotMismatchDeftxtOverlay, "deftxt\\overlay.txt");
    }
    if (cursor < 6 && localRecord->deftxtOvleff != remoteRecord->deftxtOvleff) {
        g_netSlotSyncMismatchCursor[slot] = 6;
        return DR_STR(g_netSlotMismatchDeftxtOvleff, "deftxt\\ovleff.txt");
    }
    if (cursor < 7 && localRecord->deftxtTrneff != remoteRecord->deftxtTrneff) {
        g_netSlotSyncMismatchCursor[slot] = 7;
        return DR_STR(g_netSlotMismatchDeftxtTrneff, "deftxt\\trneff.txt");
    }
    if (cursor < 8 && localRecord->deftxtUnits != remoteRecord->deftxtUnits) {
        g_netSlotSyncMismatchCursor[slot] = 8;
        return DR_STR(g_netSlotMismatchDeftxtUnits, "deftxt\\units.txt");
    }
    if (cursor < 9 && localRecord->deftxtWeapon != remoteRecord->deftxtWeapon) {
        g_netSlotSyncMismatchCursor[slot] = 9;
        return DR_STR(g_netSlotMismatchDeftxtWeapon, "deftxt\\weapon.txt");
    }
    if (cursor < 10 && localRecord->aipHeader != remoteRecord->aipHeader) {
        g_netSlotSyncMismatchCursor[slot] = 10;
        return DR_STR(g_netSlotMismatchAipHeader, "aip\\*.h");
    }
    if (cursor < 11 && localRecord->aipFsm != remoteRecord->aipFsm) {
        g_netSlotSyncMismatchCursor[slot] = 11;
        return DR_STR(g_netSlotMismatchAipFsm, "aip\\*.fsm");
    }
    if (cursor < 12 && localRecord->aipScript != remoteRecord->aipScript) {
        g_netSlotSyncMismatchCursor[slot] = 12;
        return DR_STR(g_netSlotMismatchAipScript, "aip\\*.aip");
    }
    if (cursor < 13 && localRecord->scenarioHeader != remoteRecord->scenarioHeader) {
        g_netSlotSyncMismatchCursor[slot] = 13;
        return DR_STR(g_netSlotMismatchScenarioHeader, "scenario\\*.h");
    }
    if (cursor < 14 && localRecord->scenarioFsm != remoteRecord->scenarioFsm) {
        g_netSlotSyncMismatchCursor[slot] = 14;
        return DR_STR(g_netSlotMismatchScenarioFsm, "scenario\\*.fsm");
    }
    if (cursor < 15 && localRecord->scenarioAip != remoteRecord->scenarioAip) {
        g_netSlotSyncMismatchCursor[slot] = 15;
        return DR_STR(g_netSlotMismatchScenarioAip, "scenario\\*.aip");
    }
    if (cursor < 16 && localRecord->scenarioEnd != remoteRecord->scenarioEnd) {
        g_netSlotSyncMismatchCursor[slot] = 16;
        return DR_STR(g_netSlotMismatchScenarioEnd, "scenario\\*.end");
    }
    if (cursor < 17 && localRecord->scenarioMap != remoteRecord->scenarioMap) {
        g_netSlotSyncMismatchCursor[slot] = 17;
        return DR_STR(g_netSlotMismatchScenarioMap, "scenario\\*.map");
    }
    if (cursor < 18 && localRecord->scenarioScn != remoteRecord->scenarioScn) {
        g_netSlotSyncMismatchCursor[slot] = 18;
        return DR_STR(g_netSlotMismatchScenarioScn, "scenario\\*.scn");
    }
    if (cursor < 19 && localRecord->scenarioMm != remoteRecord->scenarioMm) {
        g_netSlotSyncMismatchCursor[slot] = 19;
        return DR_STR(g_netSlotMismatchScenarioMm, "scenario\\*.mm");
    }
    if (cursor < 20 && localRecord->scenarioBrf != remoteRecord->scenarioBrf) {
        g_netSlotSyncMismatchCursor[slot] = 20;
        return DR_STR(g_netSlotMismatchScenarioBrf, "scenario\\*.brf");
    }
    if (cursor < 21 && localRecord->scenarioTxt != remoteRecord->scenarioTxt) {
        g_netSlotSyncMismatchCursor[slot] = 21;
        return DR_STR(g_netSlotMismatchScenarioTxt, "scenario\\*.txt");
    }
    if (cursor < 22 && localRecord->buildString != remoteRecord->buildString) {
        g_netSlotSyncMismatchCursor[slot] = 22;
        return DR_STR(g_netSlotMismatchExec, "Exec");
    }

    return 0;
}

// LP64 override for src/netslot_sync_records.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 DKREIGN.EXE [0x18e500, 0x18e794) (660 bytes).
// Provisional inventory symbol: sub_18e500 (ActivLink\Net.c core CRC mismatch check).
// Source path evidence: sibling routines in ActivLink\Net.c (0x18d6b0, 0x18e430).
// Compares core data/AI/build CRC fields across active remote player slots against
// the local console slot's record in g_netSlotSyncRecords (0x3130b8, legacy binding
// _provisional_records_3130b8), skipping damage.txt and scenario/* CRCs.
// Direct caller: 0x13ee05.

struct NetSlotCrcRecord {
    unsigned int deftxtAnimate;
    unsigned int deftxtBuild;
    unsigned int deftxtDamage;
    unsigned int deftxtGeneral;
    unsigned int deftxtOverlay;
    unsigned int deftxtOvleff;
    unsigned int deftxtTrneff;
    unsigned int deftxtUnits;
    unsigned int deftxtWeapon;
    unsigned int deftxtexAnimate;
    unsigned int deftxtexBuild;
    unsigned int deftxtexDamage;
    unsigned int deftxtexGeneral;
    unsigned int deftxtexOverlay;
    unsigned int deftxtexOvleff;
    unsigned int deftxtexTrneff;
    unsigned int deftxtexUnits;
    unsigned int deftxtexWeapon;
    unsigned int aipHeader;
    unsigned int aipFsm;
    unsigned int aipScript;
    unsigned int scenarioHeader;
    unsigned int scenarioFsm;
    unsigned int scenarioAip;
    unsigned int scenarioEnd;
    unsigned int scenarioMap;
    unsigned int scenarioScn;
    unsigned int scenarioMm;
    unsigned int scenarioBrf;
    unsigned int scenarioTxt;
    unsigned int scenarioExtra;
    unsigned int auxiliaryCrc;
    unsigned int buildString;
};

extern "C" {
int __fastcall NetSlot_IsPlayer(int slot); // 0x18ff00
int __fastcall NetSlot_GetConsoleSlot();   // 0x190300
extern NetSlotCrcRecord g_netSlotSyncRecords[8]; // 0x3130b8 (_provisional_records_3130b8)
}

extern "C" int __fastcall NetSlot_HasCoreCrcMismatch() {
    int allMatch = 1;

    for (int slot = 0; slot < 8; ++slot) {
        if (NetSlot_IsPlayer(slot) && NetSlot_GetConsoleSlot() != slot) {
            if (g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtAnimate != g_netSlotSyncRecords[slot].deftxtAnimate ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtBuild != g_netSlotSyncRecords[slot].deftxtBuild ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtGeneral != g_netSlotSyncRecords[slot].deftxtGeneral ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtOverlay != g_netSlotSyncRecords[slot].deftxtOverlay ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtOvleff != g_netSlotSyncRecords[slot].deftxtOvleff ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtTrneff != g_netSlotSyncRecords[slot].deftxtTrneff ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtUnits != g_netSlotSyncRecords[slot].deftxtUnits ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtWeapon != g_netSlotSyncRecords[slot].deftxtWeapon ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtexAnimate != g_netSlotSyncRecords[slot].deftxtexAnimate ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtexBuild != g_netSlotSyncRecords[slot].deftxtexBuild ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtexGeneral != g_netSlotSyncRecords[slot].deftxtexGeneral ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtexOverlay != g_netSlotSyncRecords[slot].deftxtexOverlay ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtexOvleff != g_netSlotSyncRecords[slot].deftxtexOvleff ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtexTrneff != g_netSlotSyncRecords[slot].deftxtexTrneff ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtexUnits != g_netSlotSyncRecords[slot].deftxtexUnits ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].deftxtexWeapon != g_netSlotSyncRecords[slot].deftxtexWeapon ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].aipHeader != g_netSlotSyncRecords[slot].aipHeader ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].aipFsm != g_netSlotSyncRecords[slot].aipFsm ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].aipScript != g_netSlotSyncRecords[slot].aipScript ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].auxiliaryCrc != g_netSlotSyncRecords[slot].auxiliaryCrc ||
                g_netSlotSyncRecords[NetSlot_GetConsoleSlot()].buildString != g_netSlotSyncRecords[slot].buildString) {
                allMatch = 0;
                break;
            }
        }
    }

    return !allMatch;
}

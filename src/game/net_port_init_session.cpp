// LP64 override for src/net_port_init_session.cpp (32-bit unsigned int for retail i386 DWORD fields/globals).
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x18de80, 0x18e3c8) (1352 bytes).
// Queue symbol: provisional_sub_18de80 (ActivLink\Net.c).
// Generates the local slot's multiplayer sync CRC record across data files,
// AI/scenario directories, textfiles pack class and version string. If this
// console is the host, records it locally in g_netSlotSyncRecords and marks
// g_netSlotSyncReceived; otherwise sends a 0x4143 ('CA') sync packet to host.

#include "win32_shims/io.h"
#include <stdio.h>
#include <string.h>
#include "game_report.h"
#include "retail_strings.h"

struct PackClass;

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

#pragma pack(push, 1)
struct NetCrcSyncPacket {
    unsigned short type;
    union {
        NetSlotCrcRecord crc;
        unsigned char raw[260];
    } payload;
};
#pragma pack(pop)

extern "C" {
// Existing bound/claimed functions:
unsigned int __fastcall BlockChecksum(const void *data, unsigned int size); // RVA 0x153d0 (@BlockChecksum@8)
unsigned int __fastcall Crc_File(const char *path);                         // RVA 0x15450 (@Crc_File@4)
int __fastcall Net_SendPacket(unsigned short destId, const void *packet, unsigned int size); // RVA 0x18f170 (@Net_SendPacket@12)
int __fastcall NetSlot_GetConsoleSlot(void);                                 // RVA 0x190300 (@NetSlot_GetConsoleSlot@0)
int __fastcall NetSession_ConsoleIsHost(void);                               // RVA 0x191d00 (@NetSession_ConsoleIsHost@0)
unsigned short __fastcall NetSession_GetHostId(void);                        // RVA 0x193080 (@NetSession_GetHostId@0)

// Unbound functions (proposed in handoff result.json):
unsigned int __fastcall Crc_Dir(const char *dir, const char *pattern);      // RVA 0x15540 (@Crc_Dir@8)
unsigned int __fastcall Packman_CrcClass(PackClass *packClass);             // RVA 0x87c50 (@Packman_CrcClass@4)

// Existing bound data:
extern const char g_netPortAssertFile[];     // RVA 0x20fc48 ("D:\\Dev\\Projects\\DarkReign\\ActivLink\\Net.c")
NetSlotCrcRecord g_netSlotSyncRecords[8] = {}; // RVA 0x3130b8
extern int g_netSlotSyncReceived[8];         // RVA 0x3134f8
extern PackClass textfiles;                  // RVA 0x34d6b0
extern char g_animationFile[13];             // RVA 0x34d732
extern char g_buildFile[13];                 // RVA 0x34d73f
extern char g_damageFile[13];                // RVA 0x34d74c
extern char g_terrainEffectsFile[13];        // RVA 0x34d759
extern char g_overlayFile[13];               // RVA 0x34d766
extern char g_overlayEffectsFile[13];        // RVA 0x34d773
extern char g_unitsFile[13];                 // RVA 0x34d780
extern char g_weaponFile[13];                // RVA 0x34d78d
extern char g_generalFile[13];               // RVA 0x34d79a
extern char g_originalTextPath[260];         // RVA 0x34dbde
extern char g_expansionFilePath[260];        // RVA 0x34dce2
extern char g_aiDirectory[260];              // RVA 0x34dff4
extern char g_scenarioDirectory[260];        // RVA 0x34e81c

// Unbound strings (proposed in handoff result.json):
extern const char g_netCrcGeneratingMsg[];   // RVA 0x2104c4 ("Generating CRC")
extern const char g_netCrcPathFormat[];      // RVA 0x2104bc ("%s\\%s")
extern const char g_netCrcGlobH[];           // RVA 0x2104b8 ("*.h")
extern const char g_netCrcGlobFsm[];         // RVA 0x2104b0 ("*.fsm")
extern const char g_netCrcGlobAip[];         // RVA 0x2104a8 ("*.aip")
extern const char g_netCrcGlobEnd[];         // RVA 0x2104a0 ("*.end")
extern const char g_netCrcGlobMap[];         // RVA 0x210498 ("*.map")
extern const char g_netCrcGlobScn[];         // RVA 0x210490 ("*.scn")
extern const char g_netCrcGlobMm[];          // RVA 0x210488 ("*.mm")
extern const char g_netCrcGlobBrf[];         // RVA 0x210480 ("*.brf")
extern const char g_netCrcGlobTxt[];         // RVA 0x210478 ("*.txt")
extern const char g_netCrcGlobAdd[];         // RVA 0x210470 ("*.add")
extern const char g_netCrcVersionString[];   // RVA 0x210460 ("DarkReign v1.4")

int __fastcall NetSlot_SendCrcSync(void) {
    char path[256];
    NetCrcSyncPacket packet;

    g_reportFile = g_netPortAssertFile;
    g_reportLine = 1107;
    Game_Report(0x1000, DR_STR(g_netCrcGeneratingMsg, "Generating CRC"));

    memset(&packet.payload.crc, 0, sizeof(NetSlotCrcRecord));

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_originalTextPath, g_animationFile);
    packet.payload.crc.deftxtAnimate = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_originalTextPath, g_buildFile);
    packet.payload.crc.deftxtBuild = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_originalTextPath, g_damageFile);
    packet.payload.crc.deftxtDamage = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_originalTextPath, g_generalFile);
    packet.payload.crc.deftxtGeneral = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_originalTextPath, g_overlayFile);
    packet.payload.crc.deftxtOverlay = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_originalTextPath, g_overlayEffectsFile);
    packet.payload.crc.deftxtOvleff = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_originalTextPath, g_terrainEffectsFile);
    packet.payload.crc.deftxtTrneff = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_originalTextPath, g_unitsFile);
    packet.payload.crc.deftxtUnits = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_originalTextPath, g_weaponFile);
    packet.payload.crc.deftxtWeapon = Crc_File(path);

    // Note: Retail overwrites the deftxt* fields rather than deftxtex* when
    // hashing g_expansionFilePath, leaving deftxtex* zeroed from memset.
    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_expansionFilePath, g_animationFile);
    packet.payload.crc.deftxtAnimate = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_expansionFilePath, g_buildFile);
    packet.payload.crc.deftxtBuild = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_expansionFilePath, g_damageFile);
    packet.payload.crc.deftxtDamage = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_expansionFilePath, g_generalFile);
    packet.payload.crc.deftxtGeneral = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_expansionFilePath, g_overlayFile);
    packet.payload.crc.deftxtOverlay = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_expansionFilePath, g_overlayEffectsFile);
    packet.payload.crc.deftxtOvleff = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_expansionFilePath, g_terrainEffectsFile);
    packet.payload.crc.deftxtTrneff = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_expansionFilePath, g_unitsFile);
    packet.payload.crc.deftxtUnits = Crc_File(path);

    sprintf(path, DR_STR(g_netCrcPathFormat, "%s\\%s"), g_expansionFilePath, g_weaponFile);
    packet.payload.crc.deftxtWeapon = Crc_File(path);

    packet.payload.crc.aipHeader = Crc_Dir(g_aiDirectory, DR_STR(g_netCrcGlobH, "*.h"));
    packet.payload.crc.aipFsm = Crc_Dir(g_aiDirectory, DR_STR(g_netCrcGlobFsm, "*.fsm"));
    packet.payload.crc.aipScript = Crc_Dir(g_aiDirectory, DR_STR(g_netCrcGlobAip, "*.aip"));

    if (_access(g_scenarioDirectory, 0) == 0) {
        packet.payload.crc.scenarioHeader = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobH, "*.h"));
        packet.payload.crc.scenarioFsm = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobFsm, "*.fsm"));
        packet.payload.crc.scenarioAip = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobAip, "*.aip"));
        packet.payload.crc.scenarioEnd = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobEnd, "*.end"));
        packet.payload.crc.scenarioMap = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobMap, "*.map"));
        packet.payload.crc.scenarioScn = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobScn, "*.scn"));
        // Note: Retail hashes *.map into scenarioMap a second time.
        packet.payload.crc.scenarioMap = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobMap, "*.map"));
        packet.payload.crc.scenarioMm = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobMm, "*.mm"));
        packet.payload.crc.scenarioBrf = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobBrf, "*.brf"));
        packet.payload.crc.scenarioTxt = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobTxt, "*.txt"));
        packet.payload.crc.scenarioExtra = Crc_Dir(g_scenarioDirectory, DR_STR(g_netCrcGlobAdd, "*.add"));
    }

    packet.payload.crc.auxiliaryCrc = Packman_CrcClass(&textfiles);

    strcpy(path, DR_STR(g_netCrcVersionString, "DarkReign v1.4"));
    packet.payload.crc.buildString = BlockChecksum(path, strlen(path));

    if (NetSession_ConsoleIsHost()) {
        g_netSlotSyncReceived[NetSlot_GetConsoleSlot()] = 1;
        g_netSlotSyncRecords[NetSlot_GetConsoleSlot()] = packet.payload.crc;
        return 1;
    }

    packet.type = 0x4143;
    return Net_SendPacket(NetSession_GetHostId(), &packet, sizeof(packet.type) + sizeof(NetSlotCrcRecord));
}
}

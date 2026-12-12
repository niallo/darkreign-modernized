// LP64 port override for src/tactics_init_expansion_permissions.cpp.
// Original Dark Reign campaigns (M01F-M12F, M01I-M12I, M13T, T1-T4) require
// deftxt/ (original tech levels & unit tables), whereas Expansion campaigns
// (SH1-SH7, FGX1-FGX7) and skirmish maps use deftxtEx/.
#include "dr_types.h"
#include "team_data_full.h"
#include <ctype.h>
#include <string.h>

extern "C" {
int __fastcall NetSession_IsActive();
int __fastcall NetSlot_IsPlayer(int slot);
unsigned char __fastcall Net_GetSlotClearance(int slot);
signed char __fastcall NetSlot_GetTeam(int slot);
extern int g_tacticsPostInitFlag;
extern int g_hasExpansionCd, g_expansionInstalled;
extern char g_expansionFilePath[260], g_originalTextPath[260];
extern char g_scenarioBaseName[];
extern const char *g_defaultTextDirectory;
extern int accountErrorExpansion, accountErrorBase;
extern int g_tacticsTeamPermissionError;
}

static bool isOriginalCampaignScenario(const char *name) {
    if (!name || !name[0]) return false;
    char up[32];
    size_t i = 0;
    for (; i + 1 < sizeof(up) && name[i]; ++i) {
        up[i] = static_cast<char>(toupper(static_cast<unsigned char>(name[i])));
    }
    up[i] = '\0';
    // Base campaign missions: M01F..M12F, M01I..M12I, M13T
    if (up[0] == 'M' && isdigit(static_cast<unsigned char>(up[1])) &&
        isdigit(static_cast<unsigned char>(up[2])) &&
        (up[3] == 'F' || up[3] == 'I' || up[3] == 'T') && up[4] == '\0') {
        return true;
    }
    // Base tutorial missions: T1..T4
    if (up[0] == 'T' && isdigit(static_cast<unsigned char>(up[1])) && up[2] == '\0') {
        return true;
    }
    return false;
}

extern "C" int __fastcall Tactics_InitializeExpansionPermissions() {
    g_tacticsPostInitFlag = 0;
    if (NetSession_IsActive()) {
        g_tacticsPostInitFlag = 1;
        for (int slot = 0; slot < 8; ++slot) {
            if (NetSlot_IsPlayer(slot) && Net_GetSlotClearance(slot) == 0)
                g_tacticsPostInitFlag = 0;
        }
        if (g_tacticsPostInitFlag) {
            g_tacticsPostInitFlag = 0;
            for (int slot = 0; slot < 8; ++slot) {
                if (NetSlot_IsPlayer(slot) && Net_GetSlotClearance(slot) == 2)
                    g_tacticsPostInitFlag = 1;
            }
        }
    } else if (g_hasExpansionCd && g_expansionInstalled &&
               !isOriginalCampaignScenario(g_scenarioBaseName)) {
        g_tacticsPostInitFlag = 1;
    }
    g_defaultTextDirectory = g_expansionFilePath;
    if (!g_tacticsPostInitFlag)
        g_defaultTextDirectory = g_originalTextPath;
    for (int team = 0; team < 9; ++team)
        g_teamData[team].expansionPermission = g_tacticsPostInitFlag;
    if (g_tacticsPostInitFlag && NetSession_IsActive()) {
        for (int slot = 0; slot < 8; ++slot) {
            if (NetSlot_IsPlayer(slot) && Net_GetSlotClearance(slot) != 2)
                g_teamData[NetSlot_GetTeam(slot)].expansionPermission = 0;
        }
    }
    accountErrorExpansion = 0;
    accountErrorBase = 0;
    g_tacticsTeamPermissionError = 0;
    return 0;
}

#pragma once

// Views into the same records used for saving and network transmission.
extern int &g_shellNextScreen;
extern int &g_shellPreviousScreen;
extern int &g_shellMode;
extern unsigned short &g_shellPendingTransition;
extern unsigned short &g_expansionCdMirror;
extern int &g_shellSelectedMissionId;
extern int &g_shellMaxUnlockedMissionId;
extern int &g_shellMissionWonFlag;
extern unsigned short &g_shellMissionStatusMaskHigh;
extern unsigned short &g_shellExpansionStatusMaskHigh;
extern unsigned short &g_shellMissionStatusMaskLow;
extern unsigned short &g_shellExpansionStatusMaskLow;
extern int &g_shellMissionIndex;
extern int &g_shellSideId;
extern char (&g_shellMissionName)[64];
extern int &g_shellLastMissionCode;
extern int &g_shellLastMissionSubCode;

struct LocalRoundOrders {
    int size;
    unsigned char buffer[232];
};
extern LocalRoundOrders localRoundOrders;
inline int &g_netRoundLocalOrdersSize = localRoundOrders.size;
inline auto &g_netRoundLocalOrdersBuffer = localRoundOrders.buffer;

extern "C" unsigned char g_buildingStateCanInteract[20][14];
inline auto &g_buildingStateAllowRepair = g_buildingStateCanInteract[1];
inline auto &p_31794e = g_buildingStateCanInteract[1];
inline auto &g_buildingStateAllowFriendlyEnter = g_buildingStateCanInteract[2];
inline auto &g_buildingStateAllowEnemyEnter = g_buildingStateCanInteract[3];
inline auto &g_buildingStateCanUnload = g_buildingStateCanInteract[4];
inline auto &g_buildingStateAllowSpyDetect = g_buildingStateCanInteract[5];
inline auto &g_buildingStateAllowSpyExit = g_buildingStateCanInteract[6];
inline auto &g_buildingStateAllowStealTick = g_buildingStateCanInteract[7];
inline auto &g_buildingStateAllowReturnPlans = g_buildingStateCanInteract[8];
inline auto &g_buildingStateAllowInfiltrate = g_buildingStateCanInteract[9];
inline auto &g_buildingStateAllowRearm = g_buildingStateCanInteract[11];
inline auto &g_buildingStateAllowHeal = g_buildingStateCanInteract[13];
inline auto &g_buildingStateAllowDeploy = g_buildingStateCanInteract[15];
inline auto &g_buildOrderCanRepair = g_buildingStateCanInteract[17];
inline auto &g_buildingStateAllowsUpdate = g_buildingStateCanInteract[18];
inline auto &provisional_team_enabled = g_buildingStateCanInteract[18];
inline auto &provisional_flag_317a4a = g_buildingStateCanInteract[19];

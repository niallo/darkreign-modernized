#include "header_settings.h"
#include "state_views.h"
#include <cstddef>

extern "C" {
SaveHeaderSettings headerSettings = {};
unsigned char g_buildingStateCanInteract[20][14] = {};
}

static_assert(sizeof(headerSettings) == 952);
static_assert(sizeof(g_buildingStateCanInteract) == 280);

static_assert(offsetof(SaveHeaderSettings, requestedScreen) == 4);
int &g_shellNextScreen = headerSettings.requestedScreen;
static_assert(offsetof(SaveHeaderSettings, transitionMode) == 8);
int &g_shellPreviousScreen = headerSettings.transitionMode;
static_assert(offsetof(SaveHeaderSettings, gameType) == 12);
int &g_shellMode = headerSettings.gameType;
static_assert(offsetof(SaveHeaderSettings, missionFlag) == 16);
unsigned short &g_shellPendingTransition = headerSettings.missionFlag;
static_assert(offsetof(SaveHeaderSettings, expansionCd) == 18);
unsigned short &g_expansionCdMirror = headerSettings.expansionCd;
static_assert(offsetof(SaveHeaderSettings, selectedMissionId) == 20);
int &g_shellSelectedMissionId = headerSettings.selectedMissionId;
static_assert(offsetof(SaveHeaderSettings, maxUnlockedMissionId) == 24);
int &g_shellMaxUnlockedMissionId = headerSettings.maxUnlockedMissionId;
static_assert(offsetof(SaveHeaderSettings, missionWon) == 28);
int &g_shellMissionWonFlag = headerSettings.missionWon;
static_assert(offsetof(SaveHeaderSettings, sideDbCompletedMask) == 32);
unsigned short &g_shellMissionStatusMaskHigh = headerSettings.sideDbCompletedMask;
static_assert(offsetof(SaveHeaderSettings, sideDeMaxCompleted) == 34);
unsigned short &g_shellExpansionStatusMaskHigh = headerSettings.sideDeMaxCompleted;
static_assert(offsetof(SaveHeaderSettings, sideDcCompletedMask) == 36);
unsigned short &g_shellMissionStatusMaskLow = headerSettings.sideDcCompletedMask;
static_assert(offsetof(SaveHeaderSettings, sideDdMaxCompleted) == 38);
unsigned short &g_shellExpansionStatusMaskLow = headerSettings.sideDdMaxCompleted;
static_assert(offsetof(SaveHeaderSettings, currentMissionId) == 40);
int &g_shellMissionIndex = headerSettings.currentMissionId;
static_assert(offsetof(SaveHeaderSettings, side) == 44);
int &g_shellSideId = headerSettings.side;
static_assert(offsetof(SaveHeaderSettings, missionName) == 48);
char (&g_shellMissionName)[64] = headerSettings.missionName;
static_assert(offsetof(SaveHeaderSettings, lastMissionCode) == 112);
int &g_shellLastMissionCode = headerSettings.lastMissionCode;
static_assert(offsetof(SaveHeaderSettings, lastMissionSubCode) == 116);
int &g_shellLastMissionSubCode = headerSettings.lastMissionSubCode;

LocalRoundOrders localRoundOrders = {};
static_assert(sizeof(LocalRoundOrders) == 236);
static_assert(offsetof(LocalRoundOrders, buffer) == 4);

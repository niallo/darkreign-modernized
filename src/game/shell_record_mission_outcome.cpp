// Clean-room recovery of recordOutcome (GOG 2.1.0.46 DKREIGN.EXE
// RVA [0x186ef0, 0x186ff9), 265 bytes, queue symbol: @recordOutcome@4).
//
// Records the outcome of a completed mission in headerSettings (RVA 0x20c220):
// sets missionWon, updates the faction-specific completion bitmask or max
// completed mission count for campaign missions (gameType == 0xeb), advances
// maxUnlockedMissionId up to 0xd8 when the frontier mission is won, and clamps
// selectedMissionId to at most 0xd7.

struct ShellMissionHeaderSettings {
    unsigned char pad00[0x0c];
    int gameType;                        // +0x0c (0x20c22c; 0xeb = campaign)
    unsigned char pad10[0x04];
    int selectedMissionId;               // +0x14 (0x20c234; _g_shellSelectedMissionId)
    int maxUnlockedMissionId;            // +0x18 (0x20c238; _g_shellMaxUnlockedMissionId)
    int missionWon;                      // +0x1c (0x20c23c)
    unsigned short sideDbCompletedMask;  // +0x20 (0x20c240; _g_shellMissionStatusMaskHigh)
    unsigned short sideDeMaxCompleted;   // +0x22 (0x20c242)
    unsigned short sideDcCompletedMask;  // +0x24 (0x20c244; _g_shellMissionStatusMaskLow)
    unsigned short sideDdMaxCompleted;   // +0x26 (0x20c246)
    int currentMissionId;                // +0x28 (0x20c248)
    int side;                            // +0x2c (0x20c24c; 0xdb/0xdc/0xdd/0xde)
};

extern "C" {

extern ShellMissionHeaderSettings headerSettings;  // RVA 0x20c220 (_headerSettings)

void __fastcall recordOutcome(int won)
{
    if (won) {
        headerSettings.missionWon = 1;
        if (headerSettings.gameType == 0xeb) {
            if (headerSettings.side == 0xdb) {
                headerSettings.sideDbCompletedMask |=
                    (unsigned short)(1 << (headerSettings.currentMissionId - 0xcc));
            } else if (headerSettings.side == 0xdc) {
                headerSettings.sideDcCompletedMask |=
                    (unsigned short)(1 << (headerSettings.currentMissionId - 0xcc));
            } else if (headerSettings.side == 0xde) {
                int completed = headerSettings.currentMissionId - 0xcb;
                headerSettings.sideDeMaxCompleted = (unsigned short)(
                    (completed > (int)headerSettings.sideDeMaxCompleted)
                        ? completed
                        : (int)headerSettings.sideDeMaxCompleted);
            } else if (headerSettings.side == 0xdd) {
                int completed = headerSettings.currentMissionId - 0xcb;
                headerSettings.sideDdMaxCompleted = (unsigned short)(
                    (completed > (int)headerSettings.sideDdMaxCompleted)
                        ? completed
                        : (int)headerSettings.sideDdMaxCompleted);
            }

            if (headerSettings.currentMissionId == headerSettings.maxUnlockedMissionId &&
                headerSettings.maxUnlockedMissionId < 0xd8) {
                headerSettings.maxUnlockedMissionId++;
            }
        }
    } else {
        headerSettings.missionWon = 0;
    }

    if (headerSettings.maxUnlockedMissionId <= 0xd7) {
        headerSettings.selectedMissionId = headerSettings.maxUnlockedMissionId;
    } else {
        headerSettings.selectedMissionId = 0xd7;
    }
}

}

extern "C" {

extern const double g_paletteIntensityScale = 70.4;
extern const double g_paletteIntensityStep = -0.0078125;
extern const double g_paletteIntensityCenter = 32.0;
extern const double g_paletteEffectWeight04 = 0.4;
extern const double g_paletteEffectWeight02 = 0.2;
extern const double g_paletteEffectScale025 = 0.25;
extern const double g_paletteEffectScale05 = 0.5;
extern const double g_pathDiagCostScale_1b2048 = 1.1;
extern const float terrainUnitWeight = 1.0f;
extern const float g_terrainAverageScale8 = 0.125f;
extern const float g_terrainAverageScale4 = 0.25f;
extern const double g_terrainAverageQuantizeScale = 63.5;
extern const double g_terrainAverageQuantizeBias = 64.0;
extern const float g_terrainSubsampleStep = 0.33333334f;
extern const float g_tileMaskMaxWeight = 31.0f;
extern const float g_tileMaskUnitScale = 1.0f;
extern const float g_tileMaskQuantizeScale = 63.0f;
extern const double g_tileMaskRoundBias = 0.5;
extern const double g_fogAltitudeFixedScale = 65536.0;
extern const double g_parseItInvalidFloat = -1.0;
extern const float p_1b21b0 = 0.041666668f;
extern const float p_1b21b4 = 12.0f;
extern const double g_swaveHalfPi = 1.570796327;
extern const double g_swavePi = 3.141592654;
extern const double waveSlope = -0.0625;
extern const double waveIntercept = 0.9;
extern const double waveRound = 0.5;
extern const double g_swaveOneThird = 0.3333333333333333;
extern const double g_swaveOne = 1.0;
float g_mathZero = 0.0f;
extern const double g_tfweaponBoosterScale = 256.0;
extern const float g_tfweaponDegreesToBinaryAngle = 46603.38f;
extern const double g_tfweaponRangeHalfTileOffset = 0.5;
extern const float g_tfweaponRangePixelsPerTile = 24.0f;
extern const float g_aiTeamDiagSpreadScale = 0.7092199f;
extern const double g_aiResourceEnemyScale = 1.5;
extern const double kAiCellDangerThreshold = 1e-05;
extern const float g_vortexHalfExtent = 127.5f;
extern const float g_vortexMinScale = 0.1f;
extern const double g_vortexPi = 3.141592654;
extern const float g_vortexInvFullTurn = 5.9604645e-08f;
extern const float g_vortexAreaToScale = 0.09375f;
extern const float g_vortexMaxScaleLimit = 1.0f;
extern const float g_vortexBaseDuration = 4e+02f;
extern const float g_vortexActiveStartTick = 3.8e+02f;
extern const float g_vortexGrowthRate = 0.005f;
extern const float g_vortexDecayRate = 0.02f;
extern const float g_vortexOverviewTileScale = 0.041666668f;
extern const float g_vortexOverviewMarkerOffset = 2.0f;
extern const float g_vortexBaseRadius = 128.0f;
extern const double g_vortexUnitScale = 1.0;
extern const double g_vortexNegHalf = -127.5;
extern const double g_vortexHalf = 127.5;
extern const double g_vortexFixedScale = 65536.0;
extern const double g_squadMatchAirRatioBase = 0.999999;
extern const float g_squadMatchInvalidScore = -1e+09f;
extern const float g_squadMatchMinScore = -5e+08f;
extern const double g_graphCircleHalfStepNeg = -0.04908738521875;
extern const double g_graphCircleAngleStep = 0.0981747704375;
extern const double g_graphAngleTwoPiDouble = 6.283185308;
extern const float g_graphAngleZero = 0.0f;
extern const float g_graphAngleTwoPiFloat = 6.2831855f;
extern const float g_graphAngleMaxByte = 254.0f;
extern const double g_graphAngleInvTwoPi = 0.15915494307111402;
extern const float g_unitActTerraformHalf = 0.5f;
extern const float g_unitActTerraformTableScale = 2e+01f;
extern const float g_ratingWeightScale = 1e+02f;
extern const double radiusFactor = 1.2;
extern const double tickFactor = 0.041666666666666664;
extern const float g_unitActHypotenuseScale = 0.01f;
int pathGMin = -1;
int pathFMin = -1;
int g_tacticsLastGameSpeed = -1;
unsigned char g_fogLowEnabled = 1;
unsigned char g_fogHighEnabled = 1;
unsigned short g_igiPlateWidth = 171;
unsigned short g_igiPlateHeight = 13;
int data_1d08c8 = 1;
int g_mapViewLeft = -1;
int g_mapViewRight = -1;
int g_mapHvaActiveCount = 16;
int g_mapHvaRate = 2;
int g_mapHvaEnabled = 1;
int g_unitActRetaliateStep = 6;
int proposed_data_1d9620 = 12;
int blipRecordCreateX = -1;
int blipRecordCreateY = -1;
int credits_helper_13 = -1;
unsigned char g_editBoxCursorColor = 15;
int g_aiGroupIterationTeam = -1;
unsigned char g_tfscenPlacementFailed = 0;
int g_igiCheatBufLen = -1;
int data_20bfdc = 100;
int g_creditsTitleFont = 2;
int g_creditsNameFont = 1;
int data_20bfec = 240;
int data_20bff0 = 90;
int data_20bff4 = 240;
int data_20bff8 = 135;
int data_20bffc = 240;
int data_20c000 = 188;
int data_20c004 = 240;
int data_20c008 = 238;
int data_20c00c = 240;
int data_20c010 = 290;
int g_shellMainCreditsBtnX = 240;
int g_shellMainCreditsBtnY = 340;
int g_shellMainAddonCreditsBtnX = 320;
int g_shellMainAddonCreditsBtnY = 340;
int data_20c024 = 240;
int data_20c028 = 403;
int data_20c02c = 240;
int data_20c030 = 411;
int data_20c034 = 434;
int data_20c038 = 411;
int data_20c03c = 240;
int data_20c040 = 136;
int data_20c044 = 240;
int data_20c048 = 188;
int data_20c04c = 240;
int data_20c050 = 238;
int data_20c054 = 240;
int data_20c058 = 288;
int data_20c05c = 240;
int data_20c060 = 412;
int data_20c064 = 140;
int data_20c068 = 65;
int data_20c06c = 360;
int data_20c070 = 40;
int data_20c074 = 148;
int data_20c078 = 85;
int data_20c07c = 240;
int data_20c080 = 403;
int data_20c088 = 412;
int data_20c08c = 470;
int data_20c090 = 100;
int data_20c094 = 103;
int data_20c098 = 555;
int data_20c09c = 103;
int data_20c0a0 = 103;
int data_20c0a4 = 515;
int data_20c0a8 = 141;
int data_20c0ac = 157;
int data_20c0b0 = 120;
int data_20c0b4 = 411;
int data_20c0b8 = 240;
int data_20c0bc = 403;
int data_20c0c0 = 480;
int data_20c0c4 = 412;
int g_loadSavePrevMenuBtnX = 75;
int g_loadSavePrevMenuBtnY = 413;
int g_loadSaveLoadBtnX = 189;
int g_loadSaveLoadBtnY = 413;
int g_loadSaveSaveBtnX = 353;
int g_loadSaveSaveBtnY = 413;
int g_loadSaveDeleteBtnX = 465;
int g_loadSaveDeleteBtnY = 413;
int g_loadSaveListBoxX = 43;
int g_loadSaveListBoxY = 125;
int g_loadSaveListBoxW = 363;
int g_loadSaveListBoxH = 190;
int g_loadSaveListTitleX = 225;
int g_loadSaveListTitleY = 105;
int g_loadSaveLocationX = 520;
int g_loadSaveLocationLabelY = 105;
int g_loadSaveLocationValueY = 135;
int g_loadSaveProgX = 520;
int g_loadSaveProgLabelY = 185;
int g_loadSaveProgLine1Y = 215;
int g_loadSaveProgLine2Y = 235;
int g_loadSaveProgLine3Y = 255;
int g_loadSaveSelectedNameX = 320;
int g_loadSaveSelectedNameY = 360;
int g_saveEditLeft = 260;
int g_saveEditTop = 360;
int g_saveEditWidth = 140;
int g_saveClearLeft = 220;
int g_saveClearTop = 360;
int g_saveClearWidth = 200;
int g_saveClearHeight = 20;
int data_20c148 = 415;
int data_20c14c = 123;
int data_20c150 = 363;
int data_20c154 = 430;
int data_20c158 = 370;
int data_20c15c = 60;
int data_20c160 = 40;
int g_shellCreditsExpansionColumnX = 240;
int g_shellCreditsSecondaryColumnX = 400;
int data_20c16c = 30;
int data_20c170 = 157;
int data_20c174 = 47;
int data_20c178 = 495;
int data_20c17c = 70;
int data_20c180 = 130;
int data_20c184 = 65;
int data_20c188 = 495;
int data_20c18c = 70;
int data_20c190 = 130;
int data_20c194 = 65;
int data_20c198 = 300;
int data_20c19c = 453;
int g_shellArchiveTextBoxX = 114;
int g_shellArchiveTextBoxY = 110;
int g_shellArchiveTextBoxWidth = 420;
int g_shellArchiveTextBoxHeight = 210;
int data_20c1b0 = 170;
int data_20c1b4 = 320;
int data_20c1b8 = 255;
int data_20c1bc = 50;
int data_20c1c0 = 270;
int data_20c1c4 = 40;
int data_20c1c8 = 140;
int data_20c1cc = 190;
int data_20c1d0 = 55;
int data_20c1d4 = 210;
int data_20c1d8 = 30;
int data_20c1dc = 181;
int data_20c1e0 = 211;
int data_20c1e4 = 440;
int g_shellExpLaunchBtnX = 270;
int g_shellExpLaunchBtnY = 190;
int g_shellExpPrevMenuBtnX = 75;
int g_shellExpPrevMenuBtnY = 413;
int g_shellExpMainMenuBtnX = 186;
int g_shellExpMainMenuBtnY = 413;
int g_shellExpLoadSaveBtnX = 355;
int g_shellExpLoadSaveBtnY = 413;
int g_shellExpQuitBtnX = 270;
int g_shellExpQuitBtnY = 448;
int g_shellTrainingBaseMission = 200;
int g_shellCreditsTotalHeight = -1;
int g_redwinScrollWidth = 16;
int g_redwinScrollStepHeight = 16;
int g_netSessionListReady = 1;
int g_netSessionPlayerEnumStatus = 1;
unsigned int g_editorStringChunkSize = 16;
unsigned int g_desktopAvgFrameMs = 0;
int g_popupOkResult = 23;
int g_popupCancelResult = 24;
int g_popupYesResult = 27;
int g_popupNoResult = 28;
int g_popupAbortResult = 29;

extern const int g_terrainFaceOffsets[2][3][3] = {
    {
        {0, 0, 0},
        {0, 0, 1},
        {0, 1, 1}
    }, {
        {0, 0, 0},
        {1, 0, 0},
        {1, 1, 0}
    }
};

int terrain_offsets_add0[8] = {0, 2048, 4096, 6144, 8192, 10752, 13312, 16128};

int g_mapViewCosts[] = {128, 32, 8, 2, 1};

int g_dirFromDelta_1c3650[9] = {7, 0, 1, 6, -1, 2, 5, 4, 3};

extern const unsigned char g_moveAngleDelta[2][8] = {
    {0, 32, 32, 32, 32, 224, 224, 224},
    {0, 32, 64, 64, 64, 64, 0, 0}
};

extern const unsigned char g_moveCurveIndex[2][8] = {
    {0, 2, 2, 2, 2, 1, 1, 1},
    {4, 3, 5, 5, 5, 5, 4, 4}
};

extern const unsigned char g_bypassTable_1d5488[2][8][16] = {
    {
        {1, 8, 7, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 8, 7, 1, 8, 2, 1, 9, 0, 0, 0, 0, 0, 0, 0, 0},
        {9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {7, 8, 1, 7, 8, 6, 7, 9, 0, 0, 0, 0, 0, 0, 0, 0}
    }, {
        {0, 8, 7, 1, 8, 2, 1, 9, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 8, 2, 1, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {2, 8, 0, 1, 8, 3, 1, 9, 0, 0, 0, 0, 0, 0, 0, 0},
        {2, 8, 3, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    }
};

int g_endcondBitMasks_1ea3b0[8] = {1, 2, 4, 8, 16, 32, 64, 128};

} // extern "C"

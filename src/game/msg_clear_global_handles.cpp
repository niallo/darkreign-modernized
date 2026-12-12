/*
 * Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x90780..0x90972 (498 bytes).
 * Provisional queue symbol: @provisional_sub_90780@0.
 * Clears all 99 global game message definition handles (0x3182d0..0x318458)
 * to null during Tactics_ShutdownGame (RVA 0xe5b0).
 */
extern "C" {

/* Retail .data/.bss message handle slots (0x3182d0..0x318458) */
extern void *g_msgWaterLaunch; /* RVA 0x3182d0 */
extern void *g_msgFacComplete; /* RVA 0x3182d4 */
extern void *g_msgNewFacilAvail; /* RVA 0x3182d8 */
extern void *g_msgNewUnitsAvail; /* RVA 0x3182dc */
extern void *g_msgUpgradeAvail; /* RVA 0x3182e0 */
extern void *g_msgUnitComplete; /* RVA 0x3182e4 */
extern void *g_msgVehicleComplete; /* RVA 0x3182e8 */
extern void *g_msgSfxPackUp; /* RVA 0x3182ec */
extern void *g_msgSfxUnpack; /* RVA 0x3182f0 */
extern void *g_msgSfxPowerDown; /* RVA 0x3182f4 */
extern void *g_msgSfxPowerUp; /* RVA 0x3182f8 */
extern void *g_msgBuildDestroyed; /* RVA 0x3182fc */
extern void *g_msgSfxTempGate; /* RVA 0x318300 */
extern void *g_deconstructEffect; /* RVA 0x318304 */
extern void *g_msgEndcondCompState; /* RVA 0x318308 */
extern void *g_msgEndcondNowState; /* RVA 0x31830c */
extern void *victoryEffect; /* RVA 0x318310 */
extern void *defeatEffect; /* RVA 0x318314 */
extern void *g_msgObjectFail; /* RVA 0x318318 */
extern void *g_msgMessage; /* RVA 0x31831c */
extern void *g_igiTrailErrorEffect; /* RVA 0x318320 */
extern void *g_msgUnitSelect; /* RVA 0x318324 */
extern void *g_msgNoUnitSelect; /* RVA 0x318328 */
extern void *g_msgScreenshot; /* RVA 0x31832c */
extern void *g_msgPrimSel; /* RVA 0x318330 */
extern void *g_msgCantBuildThere; /* RVA 0x318334 */
extern void *g_msgSfxButtonClick; /* RVA 0x318338 */
extern void *g_igiInsufficientFundsEffect; /* RVA 0x31833c */
extern void *g_msgUnitBuild; /* RVA 0x318340 */
extern void *g_msgNoPathAvail; /* RVA 0x318344 */
extern void *g_msgIgiLoadingGame; /* RVA 0x318348 */
extern void *g_igiQuickLoadErr1Effect; /* RVA 0x31834c */
extern void *g_igiQuickLoadErr3Effect; /* RVA 0x318350 */
extern void *g_msgIgiSavingGame; /* RVA 0x318354 */
extern void *g_igiQuickSaveConfirmSound; /* RVA 0x318358 */
extern void *g_igiConfirmPopupEffect; /* RVA 0x31835c */
extern void *g_igiGroupAssignEffect; /* RVA 0x318360 */
extern void *g_igiGroupSelectEffects[10]; /* RVA 0x318364..0x318388 */
extern void *g_gameMsgPaused; /* RVA 0x31838c */
extern void *g_gameMsgUnpaused; /* RVA 0x318390 */
extern void *g_msgUnitReceived; /* RVA 0x318394 */
extern void *g_msgUnitTransfer; /* RVA 0x318398 */
extern void *g_msgOrdGivenCredits; /* RVA 0x31839c */
extern void *g_msgGaveCredits; /* RVA 0x3183a0 */
extern void *g_relationshipAllianceChangedEffect; /* RVA 0x3183a4 */
extern void *g_relationshipNewEnemyEffect; /* RVA 0x3183a8 */
extern void *g_relationshipPathEffect; /* RVA 0x3183ac */
extern void *g_msgSfxPath; /* RVA 0x3183b0 */
extern void *g_msgPhaseOffline; /* RVA 0x3183b4 */
extern void *g_msgPhaseOnline; /* RVA 0x3183b8 */
extern void *g_msgPowerCritical; /* RVA 0x3183bc */
extern void *g_msgLowPower; /* RVA 0x3183c0 */
extern void *g_msgAllyDefeated; /* RVA 0x3183c4 */
extern void *g_msgSfxMorph; /* RVA 0x3183c8 */
extern void *g_msgFacBuild; /* RVA 0x3183cc */
extern void *g_msgSfxStartBuild; /* RVA 0x3183d0 */
extern void *g_msgPlansBackHq; /* RVA 0x3183d4 */
extern void *g_msgSpyStolePlans; /* RVA 0x3183d8 */
extern void *g_msgSfxKlaxon; /* RVA 0x3183dc */
extern void *g_msgUactSpyInfil; /* RVA 0x3183e0 */
extern void *g_msgUactSpyComp; /* RVA 0x3183e4 */
extern void *g_msgBuildingSabotaged; /* RVA 0x3183e8 */
extern void *g_empDetectedMessage; /* RVA 0x3183ec */
extern void *g_empEnemyCommsDisruptedMessage; /* RVA 0x3183f0 */
extern void *g_msgEmpCommsDisabled; /* RVA 0x3183f4 */
extern void *g_msgEmpCommsRestored; /* RVA 0x3183f8 */
extern void *g_msgPsDetected; /* RVA 0x3183fc */
extern void *g_msgPsEnemyPowerDisabled; /* RVA 0x318400 */
extern void *g_msgPsPowerSystemsOffline; /* RVA 0x318404 */
extern void *g_msgPsPowerDown; /* RVA 0x318408 */
extern void *g_msgSfxVetAchieved; /* RVA 0x31840c */
extern void *g_healthEffectFlagged; /* RVA 0x318410 */
extern void *g_healthEffectOther; /* RVA 0x318414 */
extern void *g_msgUnitCaptured; /* RVA 0x318418 */
extern void *g_msgPhaseVehicleAvail; /* RVA 0x31841c */
extern void *phaseEffectA; /* RVA 0x318420 */
extern void *phaseEffectB; /* RVA 0x318424 */
extern void *g_msgUnitDestroyed; /* RVA 0x318428 */
extern void *g_msgTemporalInstability; /* RVA 0x31842c */
extern void *g_msgSfxTempRift; /* RVA 0x318430 */
extern void *g_msgAllyAttack; /* RVA 0x318434 */
extern void *g_msgUnderAttack; /* RVA 0x318438 */
extern void *g_msgAllyUnderAttack; /* RVA 0x31843c */
extern void *g_msgAttacked; /* RVA 0x318440 */
extern void *g_projectileEffect1; /* RVA 0x318444 */
extern void *g_projectileEffect2; /* RVA 0x318448 */
extern void *g_msgSfxMenuToggle; /* RVA 0x31844c */
extern void *g_igiCantSelfDestructEffect; /* RVA 0x318450 */
extern void *g_msgChangeSpeed; /* RVA 0x318454 */
extern void *g_msgFlagMap; /* RVA 0x318458 */

void __fastcall Msg_ClearGlobalHandles(void)
{
    g_msgWaterLaunch = 0;
    g_msgFacComplete = 0;
    g_msgNewFacilAvail = 0;
    g_msgNewUnitsAvail = 0;
    g_msgUpgradeAvail = 0;
    g_msgUnitComplete = 0;
    g_msgVehicleComplete = 0;
    g_msgSfxPackUp = 0;
    g_msgSfxUnpack = 0;
    g_msgSfxPowerDown = 0;
    g_msgSfxPowerUp = 0;
    g_msgBuildDestroyed = 0;
    g_msgSfxTempGate = 0;
    g_deconstructEffect = 0;
    g_msgEndcondCompState = 0;
    g_msgEndcondNowState = 0;
    victoryEffect = 0;
    defeatEffect = 0;
    g_msgObjectFail = 0;
    g_msgMessage = 0;
    g_igiTrailErrorEffect = 0;
    g_msgUnitSelect = 0;
    g_msgNoUnitSelect = 0;
    g_msgScreenshot = 0;
    g_msgPrimSel = 0;
    g_msgCantBuildThere = 0;
    g_msgSfxButtonClick = 0;
    g_igiInsufficientFundsEffect = 0;
    g_msgUnitBuild = 0;
    g_msgNoPathAvail = 0;
    g_msgIgiLoadingGame = 0;
    g_igiQuickLoadErr1Effect = 0;
    g_igiQuickLoadErr3Effect = 0;
    g_msgIgiSavingGame = 0;
    g_igiQuickSaveConfirmSound = 0;
    g_igiConfirmPopupEffect = 0;
    g_igiGroupAssignEffect = 0;
    g_igiGroupSelectEffects[0] = 0;
    g_igiGroupSelectEffects[1] = 0;
    g_igiGroupSelectEffects[2] = 0;
    g_igiGroupSelectEffects[3] = 0;
    g_igiGroupSelectEffects[4] = 0;
    g_igiGroupSelectEffects[5] = 0;
    g_igiGroupSelectEffects[6] = 0;
    g_igiGroupSelectEffects[7] = 0;
    g_igiGroupSelectEffects[8] = 0;
    g_igiGroupSelectEffects[9] = 0;
    g_gameMsgPaused = 0;
    g_gameMsgUnpaused = 0;
    g_msgUnitReceived = 0;
    g_msgUnitTransfer = 0;
    g_msgOrdGivenCredits = 0;
    g_msgGaveCredits = 0;
    g_relationshipAllianceChangedEffect = 0;
    g_relationshipNewEnemyEffect = 0;
    g_relationshipPathEffect = 0;
    g_msgSfxPath = 0;
    g_msgPhaseOffline = 0;
    g_msgPhaseOnline = 0;
    g_msgPowerCritical = 0;
    g_msgLowPower = 0;
    g_msgAllyDefeated = 0;
    g_msgSfxMorph = 0;
    g_msgFacBuild = 0;
    g_msgSfxStartBuild = 0;
    g_msgPlansBackHq = 0;
    g_msgSpyStolePlans = 0;
    g_msgSfxKlaxon = 0;
    g_msgUactSpyInfil = 0;
    g_msgUactSpyComp = 0;
    g_msgBuildingSabotaged = 0;
    g_empDetectedMessage = 0;
    g_empEnemyCommsDisruptedMessage = 0;
    g_msgEmpCommsDisabled = 0;
    g_msgEmpCommsRestored = 0;
    g_msgPsDetected = 0;
    g_msgPsEnemyPowerDisabled = 0;
    g_msgPsPowerSystemsOffline = 0;
    g_msgPsPowerDown = 0;
    g_msgSfxVetAchieved = 0;
    g_healthEffectFlagged = 0;
    g_healthEffectOther = 0;
    g_msgUnitCaptured = 0;
    g_msgPhaseVehicleAvail = 0;
    phaseEffectA = 0;
    phaseEffectB = 0;
    g_msgUnitDestroyed = 0;
    g_msgTemporalInstability = 0;
    g_msgSfxTempRift = 0;
    g_msgAllyAttack = 0;
    g_msgUnderAttack = 0;
    g_msgAllyUnderAttack = 0;
    g_msgAttacked = 0;
    g_projectileEffect1 = 0;
    g_projectileEffect2 = 0;
    g_msgSfxMenuToggle = 0;
    g_igiCantSelfDestructEffect = 0;
    g_msgChangeSpeed = 0;
    g_msgFlagMap = 0;
}

} /* extern "C" */

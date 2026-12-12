#include "retail_strings.h"

/*
 * Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x901b0..0x9077e (1486 bytes).
 * Provisional queue symbol: @provisional_sub_901b0@0.
 * Initializes the 99 global game message definition handles (0x3182d0..0x318458)
 * by looking up each MSG_* name via Gamemsg_FindDefinition (RVA 0x638b0).
 */
extern "C" {

void *__fastcall provisional_sub_638b0(const char *name); /* RVA 0x638b0 (@provisional_sub_638b0@4) */

/* Retail .data message name strings (0x1ef55c..0x1efc78) */
extern const char g_msgStrWaterLaunch[]; /* RVA 0x1ef55c: "MSG_WATERLAUNCH" */
extern const char g_msgStrFacComplete[]; /* RVA 0x1ef56c: "MSG_FACCOMPLETE" */
extern const char g_msgStrNewFacilAvail[]; /* RVA 0x1ef57c: "MSG_NEWFACILAVAIL" */
extern const char g_msgStrNewUnitsAvail[]; /* RVA 0x1ef590: "MSG_NEWUNITSAVAIL" */
extern const char g_msgStrUpgradeAvail[]; /* RVA 0x1ef5a4: "MSG_UPGRADEAVAIL" */
extern const char g_msgStrUnitComplete[]; /* RVA 0x1ef5b8: "MSG_UNITCOMPLETE" */
extern const char g_msgStrVehicleComp[]; /* RVA 0x1ef5cc: "MSG_VEHICLECOMP" */
extern const char g_msgStrSfxPackUp[]; /* RVA 0x1ef5dc: "MSG_SFXPACKUP" */
extern const char g_msgStrSfxUnpack[]; /* RVA 0x1ef5ec: "MSG_SFXUNPACK" */
extern const char g_msgStrSfxPowerDown[]; /* RVA 0x1ef5fc: "MSG_SFXPOWERDOWN" */
extern const char g_msgStrSfxPowerUp[]; /* RVA 0x1ef610: "MSG_SFXPOWERUP" */
extern const char g_msgStrBuildDestroyed[]; /* RVA 0x1ef620: "MSG_BUILDDESTROYED" */
extern const char g_msgStrSfxTempGate[]; /* RVA 0x1ef634: "MSG_SFXTEMPGATE" */
extern const char g_msgStrSfxDeconstruct[]; /* RVA 0x1ef644: "MSG_SFXDECONSTRUCT" */
extern const char g_msgStrEndcondCompState[]; /* RVA 0x1ef658: "MSG_ENDCONDCOMPSTATE" */
extern const char g_msgStrEndcondNowState[]; /* RVA 0x1ef670: "MSG_ENDCONDNOWSTATE" */
extern const char g_msgStrMissionSuccess[]; /* RVA 0x1ef684: "MSG_MISSIONSUCCESS" */
extern const char g_msgStrMissionFailed[]; /* RVA 0x1ef698: "MSG_MISSIONFAILED" */
extern const char g_msgStrObjectFail[]; /* RVA 0x1ef6ac: "MSG_OBJECTFAIL" */
extern const char g_msgStrMessage[]; /* RVA 0x1ef6bc: "MSG_MESSAGE" */
extern const char g_msgStrNeedUnit[]; /* RVA 0x1ef6c8: "MSG_NEEDUNIT" */
extern const char g_msgStrUnitSelect[]; /* RVA 0x1ef6d8: "MSG_UNITSELECT" */
extern const char g_msgStrNoUnitSelect[]; /* RVA 0x1ef6e8: "MSG_NOUNITSELECT" */
extern const char g_msgStrScrnShot[]; /* RVA 0x1ef6fc: "MSG_SCRNSHOT" */
extern const char g_msgStrPrimSel[]; /* RVA 0x1ef70c: "MSG_PRIMSEL" */
extern const char g_msgStrCantBuildThere[]; /* RVA 0x1ef718: "MSG_CANTBUILDTHERE" */
extern const char g_msgStrSfxButtonClick[]; /* RVA 0x1ef72c: "MSG_SFXBUTTONCLICK" */
extern const char g_msgStrNoCredit[]; /* RVA 0x1ef740: "MSG_NOCREDIT" */
extern const char g_msgStrUnitBuild[]; /* RVA 0x1ef750: "MSG_UNITBUILD" */
extern const char g_msgStrNoPathAvail[]; /* RVA 0x1ef760: "MSG_NOPATHAVAIL" */
extern const char g_msgStrIgiLoadingGame[]; /* RVA 0x1ef770: "MSG_IGILOADINGGAME" */
extern const char g_msgStrSaveInvalid[]; /* RVA 0x1ef784: "MSG_SAVEINVALID" */
extern const char g_msgStrSaveOutOfDate[]; /* RVA 0x1ef794: "MSG_SAVEOUTOFDATE" */
extern const char g_msgStrIgiSavingGame[]; /* RVA 0x1ef7a8: "MSG_IGISAVINGGAME" */
extern const char g_msgStrSaveDone[]; /* RVA 0x1ef7bc: "MSG_SAVEDONE" */
extern const char g_msgStrInterfaceTerm[]; /* RVA 0x1ef7cc: "MSG_INTERFACETERM" */
extern const char g_msgStrGroupMade[]; /* RVA 0x1ef7e0: "MSG_GROUPMADE" */
extern const char g_msgStrSquad1Selected[]; /* RVA 0x1ef7f0: "MSG_SQUAD1SELECTED" */
extern const char g_msgStrSquad2Selected[]; /* RVA 0x1ef804: "MSG_SQUAD2SELECTED" */
extern const char g_msgStrSquad3Selected[]; /* RVA 0x1ef818: "MSG_SQUAD3SELECTED" */
extern const char g_msgStrSquad4Selected[]; /* RVA 0x1ef82c: "MSG_SQUAD4SELECTED" */
extern const char g_msgStrSquad5Selected[]; /* RVA 0x1ef840: "MSG_SQUAD5SELECTED" */
extern const char g_msgStrSquad6Selected[]; /* RVA 0x1ef854: "MSG_SQUAD6SELECTED" */
extern const char g_msgStrSquad7Selected[]; /* RVA 0x1ef868: "MSG_SQUAD7SELECTED" */
extern const char g_msgStrSquad8Selected[]; /* RVA 0x1ef87c: "MSG_SQUAD8SELECTED" */
extern const char g_msgStrSquad9Selected[]; /* RVA 0x1ef890: "MSG_SQUAD9SELECTED" */
extern const char g_msgStrSquad0Selected[]; /* RVA 0x1ef8a4: "MSG_SQUAD0SELECTED" */
extern const char g_msgStrPaused[]; /* RVA 0x1ef8b8: "MSG_PAUSED" */
extern const char g_msgStrUnpaused[]; /* RVA 0x1ef8c4: "MSG_UNPAUSED" */
extern const char g_msgStrUnitReceived[]; /* RVA 0x1ef8d4: "MSG_UNITRECEIVED" */
extern const char g_msgStrUnitTransfer[]; /* RVA 0x1ef8e8: "MSG_UNITTRANSFER" */
extern const char g_msgStrOrdGivenCredits[]; /* RVA 0x1ef8fc: "MSG_ORDGIVENCREDITS" */
extern const char g_msgStrGaveCredits[]; /* RVA 0x1ef910: "MSG_GAVECREDITS" */
extern const char g_msgStrAllyRequest[]; /* RVA 0x1ef920: "MSG_ALLYREQUEST" */
extern const char g_msgStrAllianceChanged[]; /* RVA 0x1ef930: "MSG_ALLIANCECHANGED" */
extern const char g_msgStrNewEnemy[]; /* RVA 0x1ef944: "MSG_NEWENEMY" */
extern const char g_msgStrSfxPath[]; /* RVA 0x1ef954: "MSG_SFXPATH" */
extern const char g_msgStrPhaseOffline[]; /* RVA 0x1ef960: "MSG_PHASEOFFLINE" */
extern const char g_msgStrPhaseOnline[]; /* RVA 0x1ef974: "MSG_PHASEONLINE" */
extern const char g_msgStrPowerCritical[]; /* RVA 0x1ef984: "MSG_POWERCRITICAL" */
extern const char g_msgStrLowPower[]; /* RVA 0x1ef998: "MSG_LOWPOWER" */
extern const char g_msgStrAllyDefeated[]; /* RVA 0x1ef9a8: "MSG_ALLYDEFEATED" */
extern const char g_msgStrSfxMorph[]; /* RVA 0x1ef9bc: "MSG_SFXMORPH" */
extern const char g_msgStrFacBuild[]; /* RVA 0x1ef9cc: "MSG_FACBUILD" */
extern const char g_msgStrSfxStartBuild[]; /* RVA 0x1ef9dc: "MSG_SFXSTARTBUILD" */
extern const char g_msgStrPlansBackHq[]; /* RVA 0x1ef9f0: "MSG_PLANSBACKHQ" */
extern const char g_msgStrSpyStolePlans[]; /* RVA 0x1efa00: "MSG_SPYSTOLEPLANS" */
extern const char g_msgStrSfxKlaxon[]; /* RVA 0x1efa14: "MSG_SFXKLAXON" */
extern const char g_msgStrUactSpyInfil[]; /* RVA 0x1efa24: "MSG_UACTSPYINFIL" */
extern const char g_msgStrUactSpyComp[]; /* RVA 0x1efa38: "MSG_UACTSPYCOMP" */
extern const char g_msgStrBuildingSabotaged[]; /* RVA 0x1efa48: "MSG_BUILDINGSABOTAGED" */
extern const char g_msgStrEmpDetected[]; /* RVA 0x1efa60: "MSG_EMPDETECTED" */
extern const char g_msgStrEmpEnemyCommsDisrupted[]; /* RVA 0x1efa70: "MSG_EMPENEMYCOMMSDISRUPTED" */
extern const char g_msgStrEmpCommsDisabled[]; /* RVA 0x1efa8c: "MSG_EMPCOMMSDISABLED" */
extern const char g_msgStrEmpCommsRestored[]; /* RVA 0x1efaa4: "MSG_EMPCOMMSRESTORED" */
extern const char g_msgStrPsDetected[]; /* RVA 0x1efabc: "MSG_PSDETECTED" */
extern const char g_msgStrPsEnemyPowerDisabled[]; /* RVA 0x1efacc: "MSG_PSENEMYPOWERDISABLED" */
extern const char g_msgStrPsPowerSystemsOffline[]; /* RVA 0x1efae8: "MSG_PSPOWERSYSTEMSOFFLINE" */
extern const char g_msgStrPsPowerDown[]; /* RVA 0x1efb04: "MSG_PSPOWERDOWN" */
extern const char g_msgStrSfxVetAchieved[]; /* RVA 0x1efb14: "MSG_SFXVETACHIEVED" */
extern const char g_msgStrUnitHealed[]; /* RVA 0x1efb28: "MSG_UNITHEALED" */
extern const char g_msgStrUnitRepaired[]; /* RVA 0x1efb38: "MSG_UNITREPAIRED" */
extern const char g_msgStrUnitCaptured[]; /* RVA 0x1efb4c: "MSG_UNITCAPTURED" */
extern const char g_msgStrPhaseVehicleAvail[]; /* RVA 0x1efb60: "MSG_PHASEVEHICLEAVAIL" */
extern const char g_msgStrSfxPhase[]; /* RVA 0x1efb78: "MSG_SFXPHASE" */
extern const char g_msgStrPhaseStateAlt[]; /* RVA 0x1efb88: "MSG_PHASESTATEALT" */
extern const char g_msgStrUnitDestroyed[]; /* RVA 0x1efb9c: "MSG_UNITDESTROYED" */
extern const char g_msgStrTemporalInstability[]; /* RVA 0x1efbb0: "MSG_TEMPORALINSTABILITY" */
extern const char g_msgStrSfxTempRift[]; /* RVA 0x1efbc8: "MSG_SFXTEMPRIFT" */
extern const char g_msgStrAllyAttack[]; /* RVA 0x1efbd8: "MSG_ALLYATTACK" */
extern const char g_msgStrUnderAttack[]; /* RVA 0x1efbe8: "MSG_UNDERATTACK" */
extern const char g_msgStrAllyUnderAttack[]; /* RVA 0x1efbf8: "MSG_ALLYUNDERATTACK" */
extern const char g_msgStrAttacked[]; /* RVA 0x1efc0c: "MSG_ATTACKED" */
extern const char g_msgStrSeismicDetect[]; /* RVA 0x1efc1c: "MSG_SEISMICDETECT" */
extern const char g_msgStrSfxRumble[]; /* RVA 0x1efc30: "MSG_SFXRUMBLE" */
extern const char g_msgStrSfxMenuToggle[]; /* RVA 0x1efc40: "MSG_SFXMENUTOGGLE" */
extern const char g_msgStrSfxNegIndicator[]; /* RVA 0x1efc54: "MSG_SFXNEGINDICATOR" */
extern const char g_msgStrChangeSpeed[]; /* RVA 0x1efc68: "MSG_CHANGESPEED" */
extern const char g_msgStrFlagMap[]; /* RVA 0x1efc78: "MSG_FLAGMAP" */

/* Retail .data/.bss message handle slots (0x3182d0..0x318458) */
extern void *g_msgWaterLaunch; /* RVA 0x3182d0 */
extern void *g_msgFacComplete; /* RVA 0x3182d4 */
extern void *g_msgNewFacilAvail; /* RVA 0x3182d8 */
extern void *g_msgNewUnitsAvail; /* RVA 0x3182dc */
extern void *g_msgUpgradeAvail; /* RVA 0x3182e0 */
extern void *g_msgUnitComplete; /* RVA 0x3182e4 (existing binding) */
extern void *g_msgVehicleComplete; /* RVA 0x3182e8 (existing binding) */
extern void *g_msgSfxPackUp; /* RVA 0x3182ec */
extern void *g_msgSfxUnpack; /* RVA 0x3182f0 */
extern void *g_msgSfxPowerDown; /* RVA 0x3182f4 */
extern void *g_msgSfxPowerUp; /* RVA 0x3182f8 */
extern void *g_msgBuildDestroyed; /* RVA 0x3182fc (existing binding) */
extern void *g_msgSfxTempGate; /* RVA 0x318300 (existing binding) */
extern void *g_deconstructEffect; /* RVA 0x318304 (existing binding) */
extern void *g_msgEndcondCompState; /* RVA 0x318308 (existing binding) */
extern void *g_msgEndcondNowState; /* RVA 0x31830c (existing binding) */
extern void *victoryEffect; /* RVA 0x318310 (existing binding) */
extern void *defeatEffect; /* RVA 0x318314 (existing binding) */
extern void *g_msgObjectFail; /* RVA 0x318318 (existing binding) */
extern void *g_msgMessage; /* RVA 0x31831c */
extern void *g_igiTrailErrorEffect; /* RVA 0x318320 (existing binding) */
extern void *g_msgUnitSelect; /* RVA 0x318324 */
extern void *g_msgNoUnitSelect; /* RVA 0x318328 */
extern void *g_msgScreenshot; /* RVA 0x31832c (existing binding) */
extern void *g_msgPrimSel; /* RVA 0x318330 */
extern void *g_msgCantBuildThere; /* RVA 0x318334 (existing binding) */
extern void *g_msgSfxButtonClick; /* RVA 0x318338 */
extern void *g_igiInsufficientFundsEffect; /* RVA 0x31833c (existing binding) */
extern void *g_msgUnitBuild; /* RVA 0x318340 */
extern void *g_msgNoPathAvail; /* RVA 0x318344 (existing binding) */
extern void *g_msgIgiLoadingGame; /* RVA 0x318348 */
extern void *g_igiQuickLoadErr1Effect; /* RVA 0x31834c (existing binding) */
extern void *g_igiQuickLoadErr3Effect; /* RVA 0x318350 (existing binding) */
extern void *g_msgIgiSavingGame; /* RVA 0x318354 */
extern void *g_igiQuickSaveConfirmSound; /* RVA 0x318358 (existing binding) */
extern void *g_igiConfirmPopupEffect; /* RVA 0x31835c (existing binding) */
extern void *g_igiGroupAssignEffect; /* RVA 0x318360 (existing binding) */
extern void *g_igiGroupSelectEffects[10]; /* RVA 0x318364..0x318388 */
extern void *g_gameMsgPaused; /* RVA 0x31838c (existing binding) */
extern void *g_gameMsgUnpaused; /* RVA 0x318390 (existing binding) */
extern void *g_msgUnitReceived; /* RVA 0x318394 */
extern void *g_msgUnitTransfer; /* RVA 0x318398 */
extern void *g_msgOrdGivenCredits; /* RVA 0x31839c */
extern void *g_msgGaveCredits; /* RVA 0x3183a0 */
extern void *g_relationshipAllianceChangedEffect; /* RVA 0x3183a4 (existing binding) */
extern void *g_relationshipNewEnemyEffect; /* RVA 0x3183a8 (existing binding) */
extern void *g_relationshipPathEffect; /* RVA 0x3183ac (existing binding) */
extern void *g_msgSfxPath; /* RVA 0x3183b0 */
extern void *g_msgPhaseOffline; /* RVA 0x3183b4 */
extern void *g_msgPhaseOnline; /* RVA 0x3183b8 */
extern void *g_msgPowerCritical; /* RVA 0x3183bc */
extern void *g_msgLowPower; /* RVA 0x3183c0 */
extern void *g_msgAllyDefeated; /* RVA 0x3183c4 */
extern void *g_msgSfxMorph; /* RVA 0x3183c8 */
extern void *g_msgFacBuild; /* RVA 0x3183cc (existing binding) */
extern void *g_msgSfxStartBuild; /* RVA 0x3183d0 (existing binding) */
extern void *g_msgPlansBackHq; /* RVA 0x3183d4 */
extern void *g_msgSpyStolePlans; /* RVA 0x3183d8 */
extern void *g_msgSfxKlaxon; /* RVA 0x3183dc */
extern void *g_msgUactSpyInfil; /* RVA 0x3183e0 */
extern void *g_msgUactSpyComp; /* RVA 0x3183e4 */
extern void *g_msgBuildingSabotaged; /* RVA 0x3183e8 */
extern void *g_empDetectedMessage; /* RVA 0x3183ec (existing binding) */
extern void *g_empEnemyCommsDisruptedMessage; /* RVA 0x3183f0 (existing binding) */
extern void *g_msgEmpCommsDisabled; /* RVA 0x3183f4 */
extern void *g_msgEmpCommsRestored; /* RVA 0x3183f8 */
extern void *g_msgPsDetected; /* RVA 0x3183fc */
extern void *g_msgPsEnemyPowerDisabled; /* RVA 0x318400 */
extern void *g_msgPsPowerSystemsOffline; /* RVA 0x318404 */
extern void *g_msgPsPowerDown; /* RVA 0x318408 */
extern void *g_msgSfxVetAchieved; /* RVA 0x31840c */
extern void *g_healthEffectFlagged; /* RVA 0x318410 (existing binding) */
extern void *g_healthEffectOther; /* RVA 0x318414 (existing binding) */
extern void *g_msgUnitCaptured; /* RVA 0x318418 */
extern void *g_msgPhaseVehicleAvail; /* RVA 0x31841c */
extern void *phaseEffectA; /* RVA 0x318420 (existing binding) */
extern void *phaseEffectB; /* RVA 0x318424 (existing binding) */
extern void *g_msgUnitDestroyed; /* RVA 0x318428 */
extern void *g_msgTemporalInstability; /* RVA 0x31842c (existing binding) */
extern void *g_msgSfxTempRift; /* RVA 0x318430 (existing binding) */
extern void *g_msgAllyAttack; /* RVA 0x318434 */
extern void *g_msgUnderAttack; /* RVA 0x318438 */
extern void *g_msgAllyUnderAttack; /* RVA 0x31843c */
extern void *g_msgAttacked; /* RVA 0x318440 */
extern void *g_projectileEffect1; /* RVA 0x318444 (existing binding) */
extern void *g_projectileEffect2; /* RVA 0x318448 (existing binding) */
extern void *g_msgSfxMenuToggle; /* RVA 0x31844c */
extern void *g_igiCantSelfDestructEffect; /* RVA 0x318450 (existing binding) */
extern void *g_msgChangeSpeed; /* RVA 0x318454 (existing binding) */
extern void *g_msgFlagMap; /* RVA 0x318458 */

// The base campaign does not load the expansion message file.
extern int g_tacticsPostInitFlag;
static void *expansionMessage(const char *name) {
    return g_tacticsPostInitFlag ? provisional_sub_638b0(name) : nullptr;
}

void __fastcall Gamemsg_InitHandles(void)
{
    g_msgWaterLaunch = provisional_sub_638b0(DR_STR(g_msgStrWaterLaunch, "MSG_WATERLAUNCH"));
    g_msgFacComplete = provisional_sub_638b0(DR_STR(g_msgStrFacComplete, "MSG_FACCOMPLETE"));
    g_msgNewFacilAvail = provisional_sub_638b0(DR_STR(g_msgStrNewFacilAvail, "MSG_NEWFACILAVAIL"));
    g_msgNewUnitsAvail = provisional_sub_638b0(DR_STR(g_msgStrNewUnitsAvail, "MSG_NEWUNITSAVAIL"));
    g_msgUpgradeAvail = provisional_sub_638b0(DR_STR(g_msgStrUpgradeAvail, "MSG_UPGRADEAVAIL"));
    g_msgUnitComplete = provisional_sub_638b0(DR_STR(g_msgStrUnitComplete, "MSG_UNITCOMPLETE"));
    g_msgVehicleComplete = provisional_sub_638b0(DR_STR(g_msgStrVehicleComp, "MSG_VEHICLECOMP"));
    g_msgSfxPackUp = provisional_sub_638b0(DR_STR(g_msgStrSfxPackUp, "MSG_SFXPACKUP"));
    g_msgSfxUnpack = provisional_sub_638b0(DR_STR(g_msgStrSfxUnpack, "MSG_SFXUNPACK"));
    g_msgSfxPowerDown = provisional_sub_638b0(DR_STR(g_msgStrSfxPowerDown, "MSG_SFXPOWERDOWN"));
    g_msgSfxPowerUp = provisional_sub_638b0(DR_STR(g_msgStrSfxPowerUp, "MSG_SFXPOWERUP"));
    g_msgBuildDestroyed = provisional_sub_638b0(DR_STR(g_msgStrBuildDestroyed, "MSG_BUILDDESTROYED"));
    g_msgSfxTempGate = provisional_sub_638b0(DR_STR(g_msgStrSfxTempGate, "MSG_SFXTEMPGATE"));
    g_deconstructEffect = provisional_sub_638b0(DR_STR(g_msgStrSfxDeconstruct, "MSG_SFXDECONSTRUCT"));
    g_msgEndcondCompState = provisional_sub_638b0(DR_STR(g_msgStrEndcondCompState, "MSG_ENDCONDCOMPSTATE"));
    g_msgEndcondNowState = provisional_sub_638b0(DR_STR(g_msgStrEndcondNowState, "MSG_ENDCONDNOWSTATE"));
    victoryEffect = provisional_sub_638b0(DR_STR(g_msgStrMissionSuccess, "MSG_MISSIONSUCCESS"));
    defeatEffect = provisional_sub_638b0(DR_STR(g_msgStrMissionFailed, "MSG_MISSIONFAILED"));
    g_msgObjectFail = provisional_sub_638b0(DR_STR(g_msgStrObjectFail, "MSG_OBJECTFAIL"));
    g_msgMessage = provisional_sub_638b0(DR_STR(g_msgStrMessage, "MSG_MESSAGE"));
    g_igiTrailErrorEffect = provisional_sub_638b0(DR_STR(g_msgStrNeedUnit, "MSG_NEEDUNIT"));
    g_msgUnitSelect = provisional_sub_638b0(DR_STR(g_msgStrUnitSelect, "MSG_UNITSELECT"));
    g_msgNoUnitSelect = provisional_sub_638b0(DR_STR(g_msgStrNoUnitSelect, "MSG_NOUNITSELECT"));
    g_msgScreenshot = provisional_sub_638b0(DR_STR(g_msgStrScrnShot, "MSG_SCRNSHOT"));
    g_msgPrimSel = provisional_sub_638b0(DR_STR(g_msgStrPrimSel, "MSG_PRIMSEL"));
    g_msgCantBuildThere = provisional_sub_638b0(DR_STR(g_msgStrCantBuildThere, "MSG_CANTBUILDTHERE"));
    g_msgSfxButtonClick = provisional_sub_638b0(DR_STR(g_msgStrSfxButtonClick, "MSG_SFXBUTTONCLICK"));
    g_igiInsufficientFundsEffect = provisional_sub_638b0(DR_STR(g_msgStrNoCredit, "MSG_NOCREDIT"));
    g_msgUnitBuild = provisional_sub_638b0(DR_STR(g_msgStrUnitBuild, "MSG_UNITBUILD"));
    g_msgNoPathAvail = provisional_sub_638b0(DR_STR(g_msgStrNoPathAvail, "MSG_NOPATHAVAIL"));
    g_msgIgiLoadingGame = provisional_sub_638b0(DR_STR(g_msgStrIgiLoadingGame, "MSG_IGILOADINGGAME"));
    g_igiQuickLoadErr1Effect = provisional_sub_638b0(DR_STR(g_msgStrSaveInvalid, "MSG_SAVEINVALID"));
    g_igiQuickLoadErr3Effect = provisional_sub_638b0(DR_STR(g_msgStrSaveOutOfDate, "MSG_SAVEOUTOFDATE"));
    g_msgIgiSavingGame = provisional_sub_638b0(DR_STR(g_msgStrIgiSavingGame, "MSG_IGISAVINGGAME"));
    g_igiQuickSaveConfirmSound = provisional_sub_638b0(DR_STR(g_msgStrSaveDone, "MSG_SAVEDONE"));
    g_igiConfirmPopupEffect = provisional_sub_638b0(DR_STR(g_msgStrInterfaceTerm, "MSG_INTERFACETERM"));
    g_igiGroupAssignEffect = provisional_sub_638b0(DR_STR(g_msgStrGroupMade, "MSG_GROUPMADE"));
    g_igiGroupSelectEffects[0] = provisional_sub_638b0(DR_STR(g_msgStrSquad1Selected, "MSG_SQUAD1SELECTED"));
    g_igiGroupSelectEffects[1] = provisional_sub_638b0(DR_STR(g_msgStrSquad2Selected, "MSG_SQUAD2SELECTED"));
    g_igiGroupSelectEffects[2] = provisional_sub_638b0(DR_STR(g_msgStrSquad3Selected, "MSG_SQUAD3SELECTED"));
    g_igiGroupSelectEffects[3] = provisional_sub_638b0(DR_STR(g_msgStrSquad4Selected, "MSG_SQUAD4SELECTED"));
    g_igiGroupSelectEffects[4] = provisional_sub_638b0(DR_STR(g_msgStrSquad5Selected, "MSG_SQUAD5SELECTED"));
    g_igiGroupSelectEffects[5] = provisional_sub_638b0(DR_STR(g_msgStrSquad6Selected, "MSG_SQUAD6SELECTED"));
    g_igiGroupSelectEffects[6] = provisional_sub_638b0(DR_STR(g_msgStrSquad7Selected, "MSG_SQUAD7SELECTED"));
    g_igiGroupSelectEffects[7] = provisional_sub_638b0(DR_STR(g_msgStrSquad8Selected, "MSG_SQUAD8SELECTED"));
    g_igiGroupSelectEffects[8] = provisional_sub_638b0(DR_STR(g_msgStrSquad9Selected, "MSG_SQUAD9SELECTED"));
    g_igiGroupSelectEffects[9] = provisional_sub_638b0(DR_STR(g_msgStrSquad0Selected, "MSG_SQUAD0SELECTED"));
    g_gameMsgPaused = provisional_sub_638b0(DR_STR(g_msgStrPaused, "MSG_PAUSED"));
    g_gameMsgUnpaused = provisional_sub_638b0(DR_STR(g_msgStrUnpaused, "MSG_UNPAUSED"));
    g_msgUnitReceived = provisional_sub_638b0(DR_STR(g_msgStrUnitReceived, "MSG_UNITRECEIVED"));
    g_msgUnitTransfer = provisional_sub_638b0(DR_STR(g_msgStrUnitTransfer, "MSG_UNITTRANSFER"));
    g_msgOrdGivenCredits = provisional_sub_638b0(DR_STR(g_msgStrOrdGivenCredits, "MSG_ORDGIVENCREDITS"));
    g_msgGaveCredits = provisional_sub_638b0(DR_STR(g_msgStrGaveCredits, "MSG_GAVECREDITS"));
    g_relationshipAllianceChangedEffect = provisional_sub_638b0(DR_STR(g_msgStrAllyRequest, "MSG_ALLYREQUEST"));
    g_relationshipNewEnemyEffect = provisional_sub_638b0(DR_STR(g_msgStrAllianceChanged, "MSG_ALLIANCECHANGED"));
    g_relationshipPathEffect = provisional_sub_638b0(DR_STR(g_msgStrNewEnemy, "MSG_NEWENEMY"));
    g_msgSfxPath = provisional_sub_638b0(DR_STR(g_msgStrSfxPath, "MSG_SFXPATH"));
    g_msgPhaseOffline = provisional_sub_638b0(DR_STR(g_msgStrPhaseOffline, "MSG_PHASEOFFLINE"));
    g_msgPhaseOnline = provisional_sub_638b0(DR_STR(g_msgStrPhaseOnline, "MSG_PHASEONLINE"));
    g_msgPowerCritical = provisional_sub_638b0(DR_STR(g_msgStrPowerCritical, "MSG_POWERCRITICAL"));
    g_msgLowPower = provisional_sub_638b0(DR_STR(g_msgStrLowPower, "MSG_LOWPOWER"));
    g_msgAllyDefeated = provisional_sub_638b0(DR_STR(g_msgStrAllyDefeated, "MSG_ALLYDEFEATED"));
    g_msgSfxMorph = provisional_sub_638b0(DR_STR(g_msgStrSfxMorph, "MSG_SFXMORPH"));
    g_msgFacBuild = provisional_sub_638b0(DR_STR(g_msgStrFacBuild, "MSG_FACBUILD"));
    g_msgSfxStartBuild = provisional_sub_638b0(DR_STR(g_msgStrSfxStartBuild, "MSG_SFXSTARTBUILD"));
    g_msgPlansBackHq = provisional_sub_638b0(DR_STR(g_msgStrPlansBackHq, "MSG_PLANSBACKHQ"));
    g_msgSpyStolePlans = provisional_sub_638b0(DR_STR(g_msgStrSpyStolePlans, "MSG_SPYSTOLEPLANS"));
    g_msgSfxKlaxon = provisional_sub_638b0(DR_STR(g_msgStrSfxKlaxon, "MSG_SFXKLAXON"));
    g_msgUactSpyInfil = provisional_sub_638b0(DR_STR(g_msgStrUactSpyInfil, "MSG_UACTSPYINFIL"));
    g_msgUactSpyComp = provisional_sub_638b0(DR_STR(g_msgStrUactSpyComp, "MSG_UACTSPYCOMP"));
    g_msgBuildingSabotaged = provisional_sub_638b0(DR_STR(g_msgStrBuildingSabotaged, "MSG_BUILDINGSABOTAGED"));
    g_empDetectedMessage = expansionMessage(DR_STR(g_msgStrEmpDetected, "MSG_EMPDETECTED"));
    g_empEnemyCommsDisruptedMessage = expansionMessage(DR_STR(g_msgStrEmpEnemyCommsDisrupted, "MSG_EMPENEMYCOMMSDISRUPTED"));
    g_msgEmpCommsDisabled = expansionMessage(DR_STR(g_msgStrEmpCommsDisabled, "MSG_EMPCOMMSDISABLED"));
    g_msgEmpCommsRestored = expansionMessage(DR_STR(g_msgStrEmpCommsRestored, "MSG_EMPCOMMSRESTORED"));
    g_msgPsDetected = expansionMessage(DR_STR(g_msgStrPsDetected, "MSG_PSDETECTED"));
    g_msgPsEnemyPowerDisabled = expansionMessage(DR_STR(g_msgStrPsEnemyPowerDisabled, "MSG_PSENEMYPOWERDISABLED"));
    g_msgPsPowerSystemsOffline = expansionMessage(DR_STR(g_msgStrPsPowerSystemsOffline, "MSG_PSPOWERSYSTEMSOFFLINE"));
    g_msgPsPowerDown = expansionMessage(DR_STR(g_msgStrPsPowerDown, "MSG_PSPOWERDOWN"));
    g_msgSfxVetAchieved = provisional_sub_638b0(DR_STR(g_msgStrSfxVetAchieved, "MSG_SFXVETACHIEVED"));
    g_healthEffectFlagged = provisional_sub_638b0(DR_STR(g_msgStrUnitHealed, "MSG_UNITHEALED"));
    g_healthEffectOther = provisional_sub_638b0(DR_STR(g_msgStrUnitRepaired, "MSG_UNITREPAIRED"));
    g_msgUnitCaptured = provisional_sub_638b0(DR_STR(g_msgStrUnitCaptured, "MSG_UNITCAPTURED"));
    g_msgPhaseVehicleAvail = provisional_sub_638b0(DR_STR(g_msgStrPhaseVehicleAvail, "MSG_PHASEVEHICLEAVAIL"));
    phaseEffectA = provisional_sub_638b0(DR_STR(g_msgStrSfxPhase, "MSG_SFXPHASE"));
    phaseEffectB = provisional_sub_638b0(DR_STR(g_msgStrPhaseStateAlt, "MSG_PHASESTATEALT"));
    g_msgUnitDestroyed = provisional_sub_638b0(DR_STR(g_msgStrUnitDestroyed, "MSG_UNITDESTROYED"));
    g_msgTemporalInstability = provisional_sub_638b0(DR_STR(g_msgStrTemporalInstability, "MSG_TEMPORALINSTABILITY"));
    g_msgSfxTempRift = provisional_sub_638b0(DR_STR(g_msgStrSfxTempRift, "MSG_SFXTEMPRIFT"));
    g_msgAllyAttack = provisional_sub_638b0(DR_STR(g_msgStrAllyAttack, "MSG_ALLYATTACK"));
    g_msgUnderAttack = provisional_sub_638b0(DR_STR(g_msgStrUnderAttack, "MSG_UNDERATTACK"));
    g_msgAllyUnderAttack = provisional_sub_638b0(DR_STR(g_msgStrAllyUnderAttack, "MSG_ALLYUNDERATTACK"));
    g_msgAttacked = provisional_sub_638b0(DR_STR(g_msgStrAttacked, "MSG_ATTACKED"));
    g_projectileEffect1 = provisional_sub_638b0(DR_STR(g_msgStrSeismicDetect, "MSG_SEISMICDETECT"));
    g_projectileEffect2 = provisional_sub_638b0(DR_STR(g_msgStrSfxRumble, "MSG_SFXRUMBLE"));
    g_msgSfxMenuToggle = provisional_sub_638b0(DR_STR(g_msgStrSfxMenuToggle, "MSG_SFXMENUTOGGLE"));
    g_igiCantSelfDestructEffect = provisional_sub_638b0(DR_STR(g_msgStrSfxNegIndicator, "MSG_SFXNEGINDICATOR"));
    g_msgChangeSpeed = expansionMessage(DR_STR(g_msgStrChangeSpeed, "MSG_CHANGESPEED"));
    g_msgFlagMap = expansionMessage(DR_STR(g_msgStrFlagMap, "MSG_FLAGMAP"));
}

} /* extern "C" */

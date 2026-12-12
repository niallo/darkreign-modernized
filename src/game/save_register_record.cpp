#include "explosion.h"
#include "sortdisp.h"
#include "save_type_descriptor.h"
extern "C" const char g_saveUnknownType[];
#include "save_type_lookup.h"
#include "game_report.h"

extern "C" {
void __fastcall Save_RegisterExplosionAnimationPointers(ExplosionAnimation *);
void __fastcall Save_RegisterAnimIteratorPointers(AnimIterator *);
void __fastcall Save_RegisterSortDisplayPointers(SortDisplayElement *);
void __fastcall Save_RegisterExplosionPointers(Explosion *);
void __fastcall Save_RegisterExplosionId(ExplosionId *);
}

// ---- provisional reconstruction of Save_RegisterRecord (RVA 0x8d250) ----
// Ordinary referring source for the 154-entry dispatch table at RVA 0x8d5b4.
extern "C" {
extern const char saveNoGetPtrFile[] = "D:\\Dev\\Projects\\DarkReign\\Save.c";
extern const char saveNoGetPtrFormat[] = "No GetPtr for %s type";
void __fastcall SaveGet_BuildId(void *record);
void __fastcall SaveGet_RegisterBuilding(void *record);
void __fastcall Save_RegisterBuildingPackagePointers(void *record);
void __fastcall Save_RegisterOverviewAreaPointers(void *record);
void __fastcall Save_RegisterOverlayPointers(void *record);
void __fastcall SaveGet_RegisterPart(void *record);
void __fastcall Save_RegisterPartDisplayInfo(void *record);
void __fastcall SaveGet_RegisterPartState(void *record);
void __fastcall Save_RegisterPriorityQueuePointers(void *record);
void __fastcall Save_RegisterProjectilePointers(void *record);
void __fastcall SaveGet_StandingOrderInfo(void *record);
void __fastcall Save_RegisterTarget(void *record);
void __fastcall Save_RegisterTrail(void *record);
void __fastcall provisional_83550(void *record);
void __fastcall Save_RegisterUnitId(void *record);
void __fastcall Save_RegisterUnitListHeader(void *record);
void __fastcall Save_RegisterUnitListElement(void *record);
void __fastcall Save_RegisterWaypoint(void *record);
void __fastcall Save_RegisterTeamDataPointers(void *record);
void __fastcall Save_RegisterSquad(void *record);
void __fastcall Save_RegisterPathNode(void *record);
void __fastcall Save_RegisterPointerPair(void *record);
void __fastcall Save_RegisterPathSearchPointers(void *record);
void __fastcall Save_RegisterUnitGroup(void *record);
void __fastcall Save_RegisterApUnitInfoPointers(void *record);
void __fastcall Save_RegisterApGllHeader(void *record);
void __fastcall Save_RegisterApGllNode(void *record);
void __fastcall Save_RegisterQueueNodePointers(void *record);
void __fastcall Save_RegisterQueueItemPointers(void *record);
void __fastcall Save_RegisterVortexHeaderPointers(void *record);
void __fastcall Save_RegisterVortexNodePointers(void *record);
void __fastcall Save_RegisterVortexOwner(void *record);
void __fastcall Swave_RegisterRecordPointers(void *record);
void __fastcall Save_RegisterConditionTreePointers(void *record);
void __fastcall SaveGet_RegisterConditionStateHeaderPointers(void *record);
void __fastcall SaveGet_RegisterConditionStateNodePointers(void *record);
void __fastcall Save_RegisterCondStatePointers(void *record);
void __fastcall SaveGet_RegisterConditionHeaderPointers(void *record);
void __fastcall SaveGet_RegisterConditionNodePointers(void *record);
void __fastcall SaveGet_RegisterConditionRecordPointers(void *record);
void __fastcall Save_RegisterRegionAdjustGllHeader(void *record);
void __fastcall Save_RegisterRegionAdjustGllNode(void *record);
void __fastcall SaveGet_RegisterRegionAdjustmentPointers(void *record);
void __fastcall Save_RegisterTrigSfListHeader(void *record);
void __fastcall Save_RegisterTriggerSpecialForcesNodePointers(void *record);
void __fastcall Save_RegisterGiveSfListHeader(void *record);
void __fastcall Save_RegisterGiveSpecialForcesNodePointers(void *record);
void __fastcall Save_RegisterGiveBonusCreditsGllHeader(void *record);
void __fastcall Save_RegisterGiveBonusCreditsGllNode(void *record);
void __fastcall Save_RegisterGameMsgDataGllHeader(void *record);
void __fastcall Save_RegisterGameMsgDataListNode(void *record);
void __fastcall Save_RegisterAipStruct(void *record);
void __fastcall SaveGet_RegisterCriteriaPointers(void *record);
void __fastcall Save_RegisterRegionIdPointers(void *record);
void __fastcall Save_RegisterCritnodeBoolean(void *record);
void __fastcall Save_RegisterUnaryCriteriaPointers(void *record);
void __fastcall Save_RegisterRegionCriteriaPointers(void *record);
void __fastcall Save_RegisterBuildItemCriteriaPointers(void *record);
void __fastcall Save_RegisterDestroyItemCriteriaPointers(void *record);
void __fastcall Save_RegisterStealPlanPointer(void *record);
void __fastcall Save_RegisterCriteriaBooleanListHeaderPointers(void *record);
void __fastcall Save_RegisterCriteriaBooleanListNodePointers(void *record);
void __fastcall Save_RegisterReleaseSfListHeader(void *record);
void __fastcall Save_RegisterReleaseSpecialForcesNode(void *record);
void __fastcall Save_RegisterIdListHeaderPointers(void *record);
void __fastcall Save_RegisterIdListNode(void *record);
void __fastcall Save_RegisterConditionTreePointer(void *record);
void __fastcall Save_RegisterUnitCllNode(void *record);
void __fastcall Save_RegisterUnitCllHeader(void *record);
void __fastcall Save_RegisterDataCllNode(void *record);
void __fastcall Save_RegisterDataCllHeader(void *record);
void __fastcall Save_RegisterTeamMapGridSortListArray(void *record);
void __fastcall Save_RegisterTeamMapGridSortEntry(void *record);
void __fastcall Save_RegisterSquadMatchingSortListHeader(void *record);
void __fastcall Save_RegisterSquadMatchingSortListElement(void *record);
void __fastcall Save_RegisterTeamMapGrid(void *record);
void __fastcall Save_RegisterValidGoalsCllNode(void *record);
void __fastcall Save_RegisterValidGoalsCllHeader(void *record);
void __fastcall Save_RegisterGoodMatchesCllNode(void *record);
void __fastcall Save_RegisterGoodMatchesCllHeader(void *record);
void __fastcall Save_RegisterSquadCllNode(void *record);
void __fastcall SaveGet_RegisterSquadCircularHeaderPointers(void *record);
void __fastcall Save_RegisterCpPriorityLevel(void *record);
void __fastcall Save_RegisterCpAccount(void *record);
void __fastcall Save_RegisterConstructionProgram(void *record);
void __fastcall Save_RegisterAipCllHeader(void *record);
void __fastcall Save_RegisterAipCllNode(void *record);
void __fastcall Save_RegisterSpecialForcesCllHeader(void *record);
void __fastcall Save_RegisterSpecialForcesCllNode(void *record);
void __fastcall Save_RegisterSpecialForcesBody(void *record);
void __fastcall Save_RegisterFsmEntry(void *record);
void __fastcall Save_RegisterSquadMatching(void *record);
void __fastcall Save_RegisterSpecialForcesPtr(void *record);
void __fastcall Save_RegisterTeam(void *record);
void __fastcall Save_RegisterStrategyMapPtr(void *record);
void __fastcall Save_RegisterStrategyMap(void *record);
void __fastcall Save_RegisterResourceDataCllHeader(void *record);
void __fastcall Save_RegisterResourceDataCllNode(void *record);
void __fastcall Save_RegisterTargetPointers(void *record);
void __fastcall Save_RegisterAiBuild(void *record);
void __fastcall SaveGet_RegisterRegionHeaderPointers(void *record);
void __fastcall SaveGet_RegisterRegionNodePointers(void *record);
void __fastcall SaveGet_RegisterHaveSpecialForcesHeaderPointers(void *record);
void __fastcall SaveGet_RegisterHaveSpecialForcesNodePointers(void *record);
void __fastcall Save_RegisterHaveSpecialForcesPointers(void *record);
void __fastcall Save_RegisterGenListHeader(void *record);
void __fastcall SaveGet_RegisterSetFlagNodePointers(void *record);
}

extern "C" void __fastcall Save_RegisterRecord(int tag, void *record) {
    switch (tag) {
    case 1: case 2: case 6: case 15: case 16: case 27: case 28: case 37: case 103: case 104:
    default:
        g_reportFile = saveNoGetPtrFile;
        g_reportLine = 723;
        Game_Report(1, saveNoGetPtrFormat, saveTypeName(tag));
        break;
    case 4:
        Save_RegisterAnimIteratorPointers(static_cast<AnimIterator *>(record));
        break;
    case 7:
        SaveGet_BuildId(record);
        break;
    case 8:
        SaveGet_RegisterBuilding(record);
        break;
    case 9:
        Save_RegisterBuildingPackagePointers(record);
        break;
    case 11:
        Save_RegisterSortDisplayPointers(static_cast<SortDisplayElement *>(record));
        break;
    case 12:
        Save_RegisterExplosionPointers(static_cast<Explosion *>(record));
        break;
    case 13:
        Save_RegisterExplosionId(static_cast<ExplosionId *>(record));
        break;
    case 17:
        Save_RegisterOverviewAreaPointers(record);
        break;
    case 18:
        Save_RegisterOverlayPointers(record);
        break;
    case 20:
        SaveGet_RegisterPart(record);
        break;
    case 21:
        Save_RegisterPartDisplayInfo(record);
        break;
    case 22:
        SaveGet_RegisterPartState(record);
        break;
    case 25:
        Save_RegisterPriorityQueuePointers(record);
        break;
    case 26:
        Save_RegisterProjectilePointers(record);
        break;
    case 29:
        SaveGet_StandingOrderInfo(record);
        break;
    case 30:
        Save_RegisterTarget(record);
        break;
    case 31:
        Save_RegisterTrail(record);
        break;
    case 32:
        provisional_83550(record);
        break;
    case 33:
        Save_RegisterUnitId(record);
        break;
    case 34:
        Save_RegisterUnitListHeader(record);
        break;
    case 35:
        Save_RegisterUnitListElement(record);
        break;
    case 38:
        Save_RegisterWaypoint(record);
        break;
    case 40:
        Save_RegisterTeamDataPointers(record);
        break;
    case 41:
        Save_RegisterSquad(record);
        break;
    case 43:
        Save_RegisterPathNode(record);
        break;
    case 46:
        Save_RegisterPointerPair(record);
        break;
    case 50:
        Save_RegisterExplosionAnimationPointers(static_cast<ExplosionAnimation *>(record));
        break;
    case 51:
        Save_RegisterPathSearchPointers(record);
        break;
    case 53:
        Save_RegisterUnitGroup(record);
        break;
    case 54:
        Save_RegisterApUnitInfoPointers(record);
        break;
    case 55:
        Save_RegisterApGllHeader(record);
        break;
    case 56:
        Save_RegisterApGllNode(record);
        break;
    case 57:
        Save_RegisterQueueNodePointers(record);
        break;
    case 58:
        Save_RegisterQueueItemPointers(record);
        break;
    case 59:
        Save_RegisterVortexHeaderPointers(record);
        break;
    case 60:
        Save_RegisterVortexNodePointers(record);
        break;
    case 61:
        Save_RegisterVortexOwner(record);
        break;
    case 62:
        Swave_RegisterRecordPointers(record);
        break;
    case 64:
        Save_RegisterConditionTreePointers(record);
        break;
    case 65:
        SaveGet_RegisterConditionStateHeaderPointers(record);
        break;
    case 66:
        SaveGet_RegisterConditionStateNodePointers(record);
        break;
    case 67:
        Save_RegisterCondStatePointers(record);
        break;
    case 68:
        SaveGet_RegisterConditionHeaderPointers(record);
        break;
    case 69:
        SaveGet_RegisterConditionNodePointers(record);
        break;
    case 70:
        SaveGet_RegisterConditionRecordPointers(record);
        break;
    case 71:
        Save_RegisterRegionAdjustGllHeader(record);
        break;
    case 72:
        Save_RegisterRegionAdjustGllNode(record);
        break;
    case 73:
        SaveGet_RegisterRegionAdjustmentPointers(record);
        break;
    case 74:
        Save_RegisterTrigSfListHeader(record);
        break;
    case 75:
        Save_RegisterTriggerSpecialForcesNodePointers(record);
        break;
    case 77:
        Save_RegisterGiveSfListHeader(record);
        break;
    case 78:
        Save_RegisterGiveSpecialForcesNodePointers(record);
        break;
    case 80:
        Save_RegisterGiveBonusCreditsGllHeader(record);
        break;
    case 81:
        Save_RegisterGiveBonusCreditsGllNode(record);
        break;
    case 83:
        Save_RegisterGameMsgDataGllHeader(record);
        break;
    case 84:
        Save_RegisterGameMsgDataListNode(record);
        break;
    case 86:
        Save_RegisterAipStruct(record);
        break;
    case 88:
        SaveGet_RegisterCriteriaPointers(record);
        break;
    case 89:
        Save_RegisterRegionIdPointers(record);
        break;
    case 91:
        Save_RegisterCritnodeBoolean(record);
        break;
    case 92:
        Save_RegisterUnaryCriteriaPointers(record);
        break;
    case 93:
        Save_RegisterRegionCriteriaPointers(record);
        break;
    case 94:
        Save_RegisterBuildItemCriteriaPointers(record);
        break;
    case 95:
        Save_RegisterDestroyItemCriteriaPointers(record);
        break;
    case 98:
        Save_RegisterStealPlanPointer(record);
        break;
    case 101:
        Save_RegisterCriteriaBooleanListHeaderPointers(record);
        break;
    case 102:
        Save_RegisterCriteriaBooleanListNodePointers(record);
        break;
    case 105:
        Save_RegisterReleaseSfListHeader(record);
        break;
    case 106:
        Save_RegisterReleaseSpecialForcesNode(record);
        break;
    case 107:
        Save_RegisterIdListHeaderPointers(record);
        break;
    case 108:
        Save_RegisterIdListNode(record);
        break;
    case 109:
        Save_RegisterConditionTreePointer(record);
        break;
    case 110:
        Save_RegisterUnitCllNode(record);
        break;
    case 111:
        Save_RegisterUnitCllHeader(record);
        break;
    case 112:
        Save_RegisterDataCllNode(record);
        break;
    case 113:
        Save_RegisterDataCllHeader(record);
        break;
    case 114:
        Save_RegisterTeamMapGridSortListArray(record);
        break;
    case 115:
        Save_RegisterTeamMapGridSortEntry(record);
        break;
    case 116:
        Save_RegisterSquadMatchingSortListHeader(record);
        break;
    case 117:
        Save_RegisterSquadMatchingSortListElement(record);
        break;
    case 118:
        Save_RegisterTeamMapGrid(record);
        break;
    case 119:
        Save_RegisterValidGoalsCllNode(record);
        break;
    case 120:
        Save_RegisterValidGoalsCllHeader(record);
        break;
    case 121:
        Save_RegisterGoodMatchesCllNode(record);
        break;
    case 122:
        Save_RegisterGoodMatchesCllHeader(record);
        break;
    case 123:
        Save_RegisterSquadCllNode(record);
        break;
    case 124:
        SaveGet_RegisterSquadCircularHeaderPointers(record);
        break;
    case 125:
        Save_RegisterCpPriorityLevel(record);
        break;
    case 126:
        Save_RegisterCpAccount(record);
        break;
    case 127:
        Save_RegisterConstructionProgram(record);
        break;
    case 128:
        Save_RegisterAipCllHeader(record);
        break;
    case 129:
        Save_RegisterAipCllNode(record);
        break;
    case 130:
        Save_RegisterSpecialForcesCllHeader(record);
        break;
    case 131:
        Save_RegisterSpecialForcesCllNode(record);
        break;
    case 132:
        Save_RegisterSpecialForcesBody(record);
        break;
    case 133:
        Save_RegisterFsmEntry(record);
        break;
    case 134:
        Save_RegisterSquadMatching(record);
        break;
    case 136:
        Save_RegisterSpecialForcesPtr(record);
        break;
    case 137:
        Save_RegisterTeam(record);
        break;
    case 138:
        Save_RegisterStrategyMapPtr(record);
        break;
    case 139:
        Save_RegisterStrategyMap(record);
        break;
    case 140:
        Save_RegisterResourceDataCllHeader(record);
        break;
    case 141:
        Save_RegisterResourceDataCllNode(record);
        break;
    case 143:
        Save_RegisterTargetPointers(record);
        break;
    case 144:
        Save_RegisterAiBuild(record);
        break;
    case 146:
        SaveGet_RegisterRegionHeaderPointers(record);
        break;
    case 147:
        SaveGet_RegisterRegionNodePointers(record);
        break;
    case 148:
        SaveGet_RegisterHaveSpecialForcesHeaderPointers(record);
        break;
    case 149:
        SaveGet_RegisterHaveSpecialForcesNodePointers(record);
        break;
    case 150:
        Save_RegisterHaveSpecialForcesPointers(record);
        break;
    case 151:
        Save_RegisterGenListHeader(record);
        break;
    case 152:
        SaveGet_RegisterSetFlagNodePointers(record);
        break;
    case 0: case 3: case 5: case 10: case 14: case 19: case 23: case 24: case 36: case 39: case 42: case 44: case 45: case 47: case 48: case 49: case 52: case 63: case 76: case 79: case 82: case 85: case 87: case 90: case 96: case 97: case 99: case 100: case 135: case 142: case 145: case 153:
        break;
    }
}

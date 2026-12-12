#include "dr_types.h"
// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x9b3f0..0x9bcb6
// (Tfendcnd.c criteria tree text writer, formerly @provisional_sub_9b3f0@12).
#include "genllist_types.h"
#include "retail_strings.h"
#include <stdio.h>

struct CritNode {
    short kind;            // +0x00
    short pad_02;          // +0x02
    union {
        GenList *children; // +0x04 (CritOR, CritAND)
        CritNode *child;   // +0x04 (CritNOT, CritONCE)
        const char *planName; // +0x04 (CritStealPlan typed)
        int param04;       // +0x04
    };
    union {
        int param08;       // +0x08
        struct {
            unsigned short pad_08;
            unsigned char planFlag; // +0x0a
            unsigned char pad_0b;
        };
    };
    union {
        GenList *idList;   // +0x0c (CritMoveUnitsToRegion, CritDestroyBuilding, CritDestroyUnit, CritCaptureUnit)
        const char *typeName; // +0x0c (CritBuildBuilding, CritBeginBuildBuilding, CritBuildUnit, CritDestroyBuildingType, CritKillUnitType)
        int param0c;       // +0x0c
    };
    int param10;           // +0x10
    int param14;           // +0x14
    int param18;           // +0x18
};

extern "C" {
void __fastcall provisional_sub_6ac30(GenList *gll);
void *__fastcall GLL_GetCurrentReference(GenList *gll);
void __fastcall provisional_sub_6ae90(GenList *gll);

extern const char g_tfendcndIdListInitEmpty[]; // RVA 0x1f368c: ""
extern const char g_tfendcndIdListInitFmt[]; // RVA 0x1f3690: "%*s"
extern const char g_tfendcndIdListWrapEmpty[]; // RVA 0x1f3694: ""
extern const char g_tfendcndIdListWrapFmt[]; // RVA 0x1f3698: "\n%*s"
extern const char g_tfendcndIdListItemFmt[]; // RVA 0x1f36a0: "%4d  "
extern const char g_tfendcndIdListNewline[]; // RVA 0x1f36a8: "\n"
extern const char g_tfendcndCritOrName[]; // RVA 0x1f36ac: "CritOR"
extern const char g_tfendcndCritOrOpenEmpty[]; // RVA 0x1f36b4: ""
extern const char g_tfendcndCritOrOpenFmt[]; // RVA 0x1f36b8: "%*s%s() {\n"
extern const char g_tfendcndCritOrCloseEmpty[]; // RVA 0x1f36c4: ""
extern const char g_tfendcndCritOrCloseFmt[]; // RVA 0x1f36c8: "%*s}\n"
extern const char g_tfendcndCritAndName[]; // RVA 0x1f36d0: "CritAND"
extern const char g_tfendcndCritAndOpenEmpty[]; // RVA 0x1f36d8: ""
extern const char g_tfendcndCritAndOpenFmt[]; // RVA 0x1f36dc: "%*s%s() {\n"
extern const char g_tfendcndCritAndCloseEmpty[]; // RVA 0x1f36e8: ""
extern const char g_tfendcndCritAndCloseFmt[]; // RVA 0x1f36ec: "%*s}\n"
extern const char g_tfendcndCritNotName[]; // RVA 0x1f36f4: "CritNOT"
extern const char g_tfendcndCritNotOpenEmpty[]; // RVA 0x1f36fc: ""
extern const char g_tfendcndCritNotOpenFmt[]; // RVA 0x1f3700: "%*s%s() {\n"
extern const char g_tfendcndCritNotCloseEmpty[]; // RVA 0x1f370c: ""
extern const char g_tfendcndCritNotCloseFmt[]; // RVA 0x1f3710: "%*s}\n"
extern const char g_tfendcndCritOnceName[]; // RVA 0x1f3718: "CritONCE"
extern const char g_tfendcndCritOnceOpenEmpty[]; // RVA 0x1f3724: ""
extern const char g_tfendcndCritOnceOpenFmt[]; // RVA 0x1f3728: "%*s%s() {\n"
extern const char g_tfendcndCritOnceCloseEmpty[]; // RVA 0x1f3734: ""
extern const char g_tfendcndCritOnceCloseFmt[]; // RVA 0x1f3738: "%*s}\n"
extern const char g_tfendcndCritHoldRegionName[]; // RVA 0x1f3740: "CritHoldRegion"
extern const char g_tfendcndCritHoldRegionEmpty[]; // RVA 0x1f3750: ""
extern const char g_tfendcndCritHoldRegionFmt[]; // RVA 0x1f3754: "%*s%s(%d %d %d)\n"
extern const char g_tfendcndCritEnemyInRegionName[]; // RVA 0x1f3768: "CritEnemyInRegion"
extern const char g_tfendcndCritEnemyInRegionEmpty[]; // RVA 0x1f377c: ""
extern const char g_tfendcndCritEnemyInRegionFmt[]; // RVA 0x1f3780: "%*s%s(%d)\n"
extern const char g_tfendcndCritEnemyInRegionCountName[]; // RVA 0x1f378c: "CritEnemyInRegion"
extern const char g_tfendcndCritEnemyInRegionCountEmpty[]; // RVA 0x1f37a0: ""
extern const char g_tfendcndCritEnemyInRegionCountFmt[]; // RVA 0x1f37a4: "%*s%s(%d %d)\n"
extern const char g_tfendcndCritInRegionName[]; // RVA 0x1f37b4: "CritInRegion"
extern const char g_tfendcndCritInRegionEmpty[]; // RVA 0x1f37c4: ""
extern const char g_tfendcndCritInRegionFmt[]; // RVA 0x1f37c8: "%*s%s(%d)\n"
extern const char g_tfendcndCritHarassRegionName[]; // RVA 0x1f37d4: "CritHarassRegion"
extern const char g_tfendcndCritHarassRegionEmpty[]; // RVA 0x1f37e8: ""
extern const char g_tfendcndCritHarassRegionFmt[]; // RVA 0x1f37ec: "%*s%s(%d %d %d)\n"
extern const char g_tfendcndCritBuildBuildingName[]; // RVA 0x1f3800: "CritBuildBuilding"
extern const char g_tfendcndCritBuildBuildingEmpty[]; // RVA 0x1f3814: ""
extern const char g_tfendcndCritBuildBuildingFmt[]; // RVA 0x1f3818: "%*s%s(%s %d %d)\n"
extern const char g_tfendcndCritBeginBuildBuildingName[]; // RVA 0x1f382c: "CritBeginBuildBuilding"
extern const char g_tfendcndCritBeginBuildBuildingEmpty[]; // RVA 0x1f3844: ""
extern const char g_tfendcndCritBeginBuildBuildingFmt[]; // RVA 0x1f3848: "%*s%s(%s %d %d)\n"
extern const char g_tfendcndCritBuildUnitName[]; // RVA 0x1f385c: "CritBuildUnit"
extern const char g_tfendcndCritBuildUnitEmpty[]; // RVA 0x1f386c: ""
extern const char g_tfendcndCritBuildUnitFmt[]; // RVA 0x1f3870: "%*s%s(%s %d)\n"
extern const char g_tfendcndCritMoveUnitsToRegionName[]; // RVA 0x1f3880: "CritMoveUnitsToRegion"
extern const char g_tfendcndCritMoveUnitsToRegionOpenEmpty[]; // RVA 0x1f3898: ""
extern const char g_tfendcndCritMoveUnitsToRegionOpenFmt[]; // RVA 0x1f389c: "%*s%s(%d) {\n"
extern const char g_tfendcndCritMoveUnitsToRegionCloseEmpty[]; // RVA 0x1f38ac: ""
extern const char g_tfendcndCritMoveUnitsToRegionCloseFmt[]; // RVA 0x1f38b0: "%*s}\n"
extern const char g_tfendcndCritDestroyBuildingName[]; // RVA 0x1f38b8: "CritDestroyBuilding"
extern const char g_tfendcndCritDestroyBuildingOpenEmpty[]; // RVA 0x1f38cc: ""
extern const char g_tfendcndCritDestroyBuildingOpenFmt[]; // RVA 0x1f38d0: "%*s%s() {\n"
extern const char g_tfendcndCritDestroyBuildingCloseEmpty[]; // RVA 0x1f38dc: ""
extern const char g_tfendcndCritDestroyBuildingCloseFmt[]; // RVA 0x1f38e0: "%*s}\n"
extern const char g_tfendcndCritDestroyUnitName[]; // RVA 0x1f38e8: "CritDestroyUnit"
extern const char g_tfendcndCritDestroyUnitOpenEmpty[]; // RVA 0x1f38f8: ""
extern const char g_tfendcndCritDestroyUnitOpenFmt[]; // RVA 0x1f38fc: "%*s%s() {\n"
extern const char g_tfendcndCritDestroyUnitCloseEmpty[]; // RVA 0x1f3908: ""
extern const char g_tfendcndCritDestroyUnitCloseFmt[]; // RVA 0x1f390c: "%*s}\n"
extern const char g_tfendcndCritCaptureUnitName[]; // RVA 0x1f3914: "CritCaptureUnit"
extern const char g_tfendcndCritCaptureUnitOpenEmpty[]; // RVA 0x1f3924: ""
extern const char g_tfendcndCritCaptureUnitOpenFmt[]; // RVA 0x1f3928: "%*s%s() {\n"
extern const char g_tfendcndCritCaptureUnitCloseEmpty[]; // RVA 0x1f3934: ""
extern const char g_tfendcndCritCaptureUnitCloseFmt[]; // RVA 0x1f3938: "%*s}\n"
extern const char g_tfendcndCritCollectWaterName[]; // RVA 0x1f3940: "CritCollectWater"
extern const char g_tfendcndCritCollectWaterEmpty[]; // RVA 0x1f3954: ""
extern const char g_tfendcndCritCollectWaterFmt[]; // RVA 0x1f3958: "%*s%s(%d)\n"
extern const char g_tfendcndCritCollectMineralName[]; // RVA 0x1f3964: "CritCollectMineral"
extern const char g_tfendcndCritCollectMineralEmpty[]; // RVA 0x1f3978: ""
extern const char g_tfendcndCritCollectMineralFmt[]; // RVA 0x1f397c: "%*s%s(%d)\n"
extern const char g_tfendcndCritKillTeamUnitsName[]; // RVA 0x1f3988: "CritKillTeamUnits"
extern const char g_tfendcndCritKillTeamUnitsEmpty[]; // RVA 0x1f399c: ""
extern const char g_tfendcndCritKillTeamUnitsFmt[]; // RVA 0x1f39a0: "%*s%s(%d %d)\n"
extern const char g_tfendcndCritKillEnemyUnitsName[]; // RVA 0x1f39b0: "CritKillEnemyUnits"
extern const char g_tfendcndCritKillEnemyUnitsEmpty[]; // RVA 0x1f39c4: ""
extern const char g_tfendcndCritKillEnemyUnitsFmt[]; // RVA 0x1f39c8: "%*s%s(%d)\n"
extern const char g_tfendcndCritLessUnitsThanEnemyName[]; // RVA 0x1f39d4: "CritLessUnitsThanEnemy"
extern const char g_tfendcndCritLessUnitsThanEnemyEmpty[]; // RVA 0x1f39ec: ""
extern const char g_tfendcndCritLessUnitsThanEnemyFmt[]; // RVA 0x1f39f0: "%*s%s(%d)\n"
extern const char g_tfendcndCritMoreUnitsThanEnemyName[]; // RVA 0x1f39fc: "CritMoreUnitsThanEnemy"
extern const char g_tfendcndCritMoreUnitsThanEnemyEmpty[]; // RVA 0x1f3a14: ""
extern const char g_tfendcndCritMoreUnitsThanEnemyFmt[]; // RVA 0x1f3a18: "%*s%s(%d)\n"
extern const char g_tfendcndCritDestroyTeamBuildingsName[]; // RVA 0x1f3a24: "CritDestroyTeamBuildings"
extern const char g_tfendcndCritDestroyTeamBuildingsEmpty[]; // RVA 0x1f3a40: ""
extern const char g_tfendcndCritDestroyTeamBuildingsFmt[]; // RVA 0x1f3a44: "%*s%s(%d %d)\n"
extern const char g_tfendcndCritDestroyEnemyBuildingsName[]; // RVA 0x1f3a54: "CritDestroyEnemyBuildings"
extern const char g_tfendcndCritDestroyEnemyBuildingsEmpty[]; // RVA 0x1f3a70: ""
extern const char g_tfendcndCritDestroyEnemyBuildingsFmt[]; // RVA 0x1f3a74: "%*s%s(%d)\n"
extern const char g_tfendcndCritDestroyBuildingTypeName[]; // RVA 0x1f3a80: "CritDestroyBuildingType"
extern const char g_tfendcndCritDestroyBuildingTypeEmpty[]; // RVA 0x1f3a98: ""
extern const char g_tfendcndCritDestroyBuildingTypeFmt[]; // RVA 0x1f3a9c: "%*s%s(%s %d)\n"
extern const char g_tfendcndCritKillUnitTypeName[]; // RVA 0x1f3aac: "CritKillUnitType"
extern const char g_tfendcndCritKillUnitTypeEmpty[]; // RVA 0x1f3ac0: ""
extern const char g_tfendcndCritKillUnitTypeFmt[]; // RVA 0x1f3ac4: "%*s%s(%s %d)\n"
extern const char g_tfendcndCritKillAllName[]; // RVA 0x1f3ad4: "CritKillAll"
extern const char g_tfendcndCritKillAllEmpty[]; // RVA 0x1f3ae0: ""
extern const char g_tfendcndCritKillAllFmt[]; // RVA 0x1f3ae4: "%*s%s()\n"
extern const char g_tfendcndCritKillAllAndAlliesName[]; // RVA 0x1f3af0: "CritKillAllAndAllies"
extern const char g_tfendcndCritKillAllAndAlliesEmpty[]; // RVA 0x1f3b08: ""
extern const char g_tfendcndCritKillAllAndAlliesFmt[]; // RVA 0x1f3b0c: "%*s%s()\n"
extern const char g_tfendcndCritTimerName[]; // RVA 0x1f3b18: "CritTimer"
extern const char g_tfendcndCritTimerEmpty[]; // RVA 0x1f3b24: ""
extern const char g_tfendcndCritTimerFmt[]; // RVA 0x1f3b28: "%*s%s(%d)\n"
extern const char g_tfendcndCritTimerGameName[]; // RVA 0x1f3b34: "CritTimerGame"
extern const char g_tfendcndCritTimerGameEmpty[]; // RVA 0x1f3b44: ""
extern const char g_tfendcndCritTimerGameFmt[]; // RVA 0x1f3b48: "%*s%s(%d)\n"
extern const char g_tfendcndCritStealPlanIdName[]; // RVA 0x1f3b54: "CritStealPlan"
extern const char g_tfendcndCritStealPlanIdEmpty[]; // RVA 0x1f3b64: ""
extern const char g_tfendcndCritStealPlanIdFmt[]; // RVA 0x1f3b68: "%*s%s(%d)\n"
extern const char g_tfendcndCritStealPlanTypedName[]; // RVA 0x1f3b74: "CritStealPlan"
extern const char g_tfendcndCritStealPlanTypedEmpty[]; // RVA 0x1f3b84: ""
extern const char g_tfendcndCritStealPlanTypedFmt[]; // RVA 0x1f3b88: "%*s%s(%d %s)\n"

static inline void Tfendcnd_WriteIdList(FILE *fp, GenList *list, int indent)
{
    int col = 0;
    if (list && !GLL_Empty(list)) {
        fprintf(fp, DR_STR(g_tfendcndIdListInitFmt, "%*s"), indent, DR_STR(g_tfendcndIdListInitEmpty, ""));
        provisional_sub_6ac30(list);
        while (!GLL_OffRight(list)) {
            if (col > 80) {
                fprintf(fp, DR_STR(g_tfendcndIdListWrapFmt, "\n%*s"), indent, DR_STR(g_tfendcndIdListWrapEmpty, ""));
            }
            col += 6;
            fprintf(fp, DR_STR(g_tfendcndIdListItemFmt, "%4d  "), static_cast<int>(reinterpret_cast<dr_iptr>(GLL_GetCurrentReference(list))));
            provisional_sub_6ae90(list);
        }
        fprintf(fp, DR_STR(g_tfendcndIdListNewline, "\n"));
    }
}

int __fastcall Tfendcnd_WriteCriteria(FILE *fp, CritNode *node, int indent)
{
    switch (node->kind) {
    case 0:
        fprintf(fp, DR_STR(g_tfendcndCritOrOpenFmt, "%*s%s() {\n"), indent, DR_STR(g_tfendcndCritOrOpenEmpty, ""), DR_STR(g_tfendcndCritOrName, "CritOR"));
        provisional_sub_6ac30(node->children);
        while (!GLL_OffRight(node->children)) {
            Tfendcnd_WriteCriteria(fp, (CritNode *)GLL_GetCurrentReference(node->children), indent + 2);
            provisional_sub_6ae90(node->children);
        }
        fprintf(fp, DR_STR(g_tfendcndCritOrCloseFmt, "%*s}\n"), indent, DR_STR(g_tfendcndCritOrCloseEmpty, ""));
        break;
    case 1:
        fprintf(fp, DR_STR(g_tfendcndCritAndOpenFmt, "%*s%s() {\n"), indent, DR_STR(g_tfendcndCritAndOpenEmpty, ""), DR_STR(g_tfendcndCritAndName, "CritAND"));
        provisional_sub_6ac30(node->children);
        while (!GLL_OffRight(node->children)) {
            Tfendcnd_WriteCriteria(fp, (CritNode *)GLL_GetCurrentReference(node->children), indent + 2);
            provisional_sub_6ae90(node->children);
        }
        fprintf(fp, DR_STR(g_tfendcndCritAndCloseFmt, "%*s}\n"), indent, DR_STR(g_tfendcndCritAndCloseEmpty, ""));
        break;
    case 2:
        fprintf(fp, DR_STR(g_tfendcndCritNotOpenFmt, "%*s%s() {\n"), indent, DR_STR(g_tfendcndCritNotOpenEmpty, ""), DR_STR(g_tfendcndCritNotName, "CritNOT"));
        Tfendcnd_WriteCriteria(fp, node->child, indent + 2);
        fprintf(fp, DR_STR(g_tfendcndCritNotCloseFmt, "%*s}\n"), indent, DR_STR(g_tfendcndCritNotCloseEmpty, ""));
        break;
    case 3:
        fprintf(fp, DR_STR(g_tfendcndCritHoldRegionFmt, "%*s%s(%d %d %d)\n"), indent, DR_STR(g_tfendcndCritHoldRegionEmpty, ""), DR_STR(g_tfendcndCritHoldRegionName, "CritHoldRegion"), node->param08, node->param10, node->param14);
        break;
    case 4:
        fprintf(fp, DR_STR(g_tfendcndCritHarassRegionFmt, "%*s%s(%d %d %d)\n"), indent, DR_STR(g_tfendcndCritHarassRegionEmpty, ""), DR_STR(g_tfendcndCritHarassRegionName, "CritHarassRegion"), node->param08, node->param10, node->param14);
        break;
    case 5:
        fprintf(fp, DR_STR(g_tfendcndCritBuildBuildingFmt, "%*s%s(%s %d %d)\n"), indent, DR_STR(g_tfendcndCritBuildBuildingEmpty, ""), DR_STR(g_tfendcndCritBuildBuildingName, "CritBuildBuilding"), node->typeName, node->param04, node->param14);
        break;
    case 6:
        fprintf(fp, DR_STR(g_tfendcndCritBuildUnitFmt, "%*s%s(%s %d)\n"), indent, DR_STR(g_tfendcndCritBuildUnitEmpty, ""), DR_STR(g_tfendcndCritBuildUnitName, "CritBuildUnit"), node->typeName, node->param14);
        break;
    case 7:
        fprintf(fp, DR_STR(g_tfendcndCritMoveUnitsToRegionOpenFmt, "%*s%s(%d) {\n"), indent, DR_STR(g_tfendcndCritMoveUnitsToRegionOpenEmpty, ""), DR_STR(g_tfendcndCritMoveUnitsToRegionName, "CritMoveUnitsToRegion"), node->param04, node->param10);
        Tfendcnd_WriteIdList(fp, node->idList, indent + 2);
        fprintf(fp, DR_STR(g_tfendcndCritMoveUnitsToRegionCloseFmt, "%*s}\n"), indent, DR_STR(g_tfendcndCritMoveUnitsToRegionCloseEmpty, ""));
        break;
    case 8:
        fprintf(fp, DR_STR(g_tfendcndCritDestroyBuildingOpenFmt, "%*s%s() {\n"), indent, DR_STR(g_tfendcndCritDestroyBuildingOpenEmpty, ""), DR_STR(g_tfendcndCritDestroyBuildingName, "CritDestroyBuilding"));
        Tfendcnd_WriteIdList(fp, node->idList, indent + 2);
        fprintf(fp, DR_STR(g_tfendcndCritDestroyBuildingCloseFmt, "%*s}\n"), indent, DR_STR(g_tfendcndCritDestroyBuildingCloseEmpty, ""));
        break;
    case 9:
        fprintf(fp, DR_STR(g_tfendcndCritDestroyUnitOpenFmt, "%*s%s() {\n"), indent, DR_STR(g_tfendcndCritDestroyUnitOpenEmpty, ""), DR_STR(g_tfendcndCritDestroyUnitName, "CritDestroyUnit"));
        Tfendcnd_WriteIdList(fp, node->idList, indent + 2);
        fprintf(fp, DR_STR(g_tfendcndCritDestroyUnitCloseFmt, "%*s}\n"), indent, DR_STR(g_tfendcndCritDestroyUnitCloseEmpty, ""));
        break;
    case 10:
        fprintf(fp, DR_STR(g_tfendcndCritCaptureUnitOpenFmt, "%*s%s() {\n"), indent, DR_STR(g_tfendcndCritCaptureUnitOpenEmpty, ""), DR_STR(g_tfendcndCritCaptureUnitName, "CritCaptureUnit"));
        Tfendcnd_WriteIdList(fp, node->idList, indent + 2);
        fprintf(fp, DR_STR(g_tfendcndCritCaptureUnitCloseFmt, "%*s}\n"), indent, DR_STR(g_tfendcndCritCaptureUnitCloseEmpty, ""));
        break;
    case 11:
        fprintf(fp, DR_STR(g_tfendcndCritCollectMineralFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritCollectMineralEmpty, ""), DR_STR(g_tfendcndCritCollectMineralName, "CritCollectMineral"), node->param04);
        break;
    case 12:
        fprintf(fp, DR_STR(g_tfendcndCritCollectWaterFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritCollectWaterEmpty, ""), DR_STR(g_tfendcndCritCollectWaterName, "CritCollectWater"), node->param04);
        break;
    case 13:
        fprintf(fp, DR_STR(g_tfendcndCritKillTeamUnitsFmt, "%*s%s(%d %d)\n"), indent, DR_STR(g_tfendcndCritKillTeamUnitsEmpty, ""), DR_STR(g_tfendcndCritKillTeamUnitsName, "CritKillTeamUnits"), node->param04, node->param08);
        break;
    case 14:
        fprintf(fp, DR_STR(g_tfendcndCritKillEnemyUnitsFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritKillEnemyUnitsEmpty, ""), DR_STR(g_tfendcndCritKillEnemyUnitsName, "CritKillEnemyUnits"), node->param08);
        break;
    case 15:
        fprintf(fp, DR_STR(g_tfendcndCritDestroyTeamBuildingsFmt, "%*s%s(%d %d)\n"), indent, DR_STR(g_tfendcndCritDestroyTeamBuildingsEmpty, ""), DR_STR(g_tfendcndCritDestroyTeamBuildingsName, "CritDestroyTeamBuildings"), node->param04, node->param08);
        break;
    case 16:
        fprintf(fp, DR_STR(g_tfendcndCritDestroyEnemyBuildingsFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritDestroyEnemyBuildingsEmpty, ""), DR_STR(g_tfendcndCritDestroyEnemyBuildingsName, "CritDestroyEnemyBuildings"), node->param08);
        break;
    case 17:
        fprintf(fp, DR_STR(g_tfendcndCritKillAllFmt, "%*s%s()\n"), indent, DR_STR(g_tfendcndCritKillAllEmpty, ""), DR_STR(g_tfendcndCritKillAllName, "CritKillAll"));
        break;
    case 18:
        fprintf(fp, DR_STR(g_tfendcndCritKillAllAndAlliesFmt, "%*s%s()\n"), indent, DR_STR(g_tfendcndCritKillAllAndAlliesEmpty, ""), DR_STR(g_tfendcndCritKillAllAndAlliesName, "CritKillAllAndAllies"));
        break;
    case 19:
        fprintf(fp, DR_STR(g_tfendcndCritDestroyBuildingTypeFmt, "%*s%s(%s %d)\n"), indent, DR_STR(g_tfendcndCritDestroyBuildingTypeEmpty, ""), DR_STR(g_tfendcndCritDestroyBuildingTypeName, "CritDestroyBuildingType"), node->typeName, node->param18);
        break;
    case 20:
        fprintf(fp, DR_STR(g_tfendcndCritMoreUnitsThanEnemyFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritMoreUnitsThanEnemyEmpty, ""), DR_STR(g_tfendcndCritMoreUnitsThanEnemyName, "CritMoreUnitsThanEnemy"), node->param08);
        break;
    case 21:
        fprintf(fp, DR_STR(g_tfendcndCritLessUnitsThanEnemyFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritLessUnitsThanEnemyEmpty, ""), DR_STR(g_tfendcndCritLessUnitsThanEnemyName, "CritLessUnitsThanEnemy"), node->param08);
        break;
    case 22:
        fprintf(fp, DR_STR(g_tfendcndCritTimerFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritTimerEmpty, ""), DR_STR(g_tfendcndCritTimerName, "CritTimer"), node->param04);
        break;
    case 23:
        fprintf(fp, DR_STR(g_tfendcndCritTimerGameFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritTimerGameEmpty, ""), DR_STR(g_tfendcndCritTimerGameName, "CritTimerGame"), node->param04);
        break;
    case 24:
        fprintf(fp, DR_STR(g_tfendcndCritStealPlanTypedFmt, "%*s%s(%d %s)\n"), indent, DR_STR(g_tfendcndCritStealPlanTypedEmpty, ""), DR_STR(g_tfendcndCritStealPlanTypedName, "CritStealPlan"), (int)node->planFlag, node->planName);
        break;
    case 25:
        fprintf(fp, DR_STR(g_tfendcndCritEnemyInRegionFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritEnemyInRegionEmpty, ""), DR_STR(g_tfendcndCritEnemyInRegionName, "CritEnemyInRegion"), node->param08);
        break;
    case 26:
        fprintf(fp, DR_STR(g_tfendcndCritInRegionFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritInRegionEmpty, ""), DR_STR(g_tfendcndCritInRegionName, "CritInRegion"), node->param08);
        break;
    case 27:
        fprintf(fp, DR_STR(g_tfendcndCritBeginBuildBuildingFmt, "%*s%s(%s %d %d)\n"), indent, DR_STR(g_tfendcndCritBeginBuildBuildingEmpty, ""), DR_STR(g_tfendcndCritBeginBuildBuildingName, "CritBeginBuildBuilding"), node->typeName, node->param04, node->param14);
        break;
    case 28:
        fprintf(fp, DR_STR(g_tfendcndCritStealPlanIdFmt, "%*s%s(%d)\n"), indent, DR_STR(g_tfendcndCritStealPlanIdEmpty, ""), DR_STR(g_tfendcndCritStealPlanIdName, "CritStealPlan"), node->param04);
        break;
    case 29:
        fprintf(fp, DR_STR(g_tfendcndCritEnemyInRegionCountFmt, "%*s%s(%d %d)\n"), indent, DR_STR(g_tfendcndCritEnemyInRegionCountEmpty, ""), DR_STR(g_tfendcndCritEnemyInRegionCountName, "CritEnemyInRegion"), node->param08, node->param04);
        break;
    case 30:
        fprintf(fp, DR_STR(g_tfendcndCritKillUnitTypeFmt, "%*s%s(%s %d)\n"), indent, DR_STR(g_tfendcndCritKillUnitTypeEmpty, ""), DR_STR(g_tfendcndCritKillUnitTypeName, "CritKillUnitType"), node->typeName, node->param18);
        break;
    case 31:
        fprintf(fp, DR_STR(g_tfendcndCritOnceOpenFmt, "%*s%s() {\n"), indent, DR_STR(g_tfendcndCritOnceOpenEmpty, ""), DR_STR(g_tfendcndCritOnceName, "CritONCE"));
        Tfendcnd_WriteCriteria(fp, node->child, indent + 2);
        fprintf(fp, DR_STR(g_tfendcndCritOnceCloseFmt, "%*s}\n"), indent, DR_STR(g_tfendcndCritOnceCloseEmpty, ""));
        break;
    }
    return 1;
}
}

// LP64 override for src/build_refresh_team_relations.cpp
// (Build_RefreshTeamRelations + Build_UpdateAnimation).
// Uses canonical LP64 Building / BuildingType (building_full.h) and void* sprite handle.

#include "building_full.h"
#include "team_data.h"
#include "unit_id.h"

struct BuildTeamIterator {
    unsigned state[16];
};

extern "C" {
extern int g_viewTeam;
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
void __fastcall Ovl_SetPaletteMode(Overlay *overlay, unsigned state, unsigned palette);
void __fastcall Unit_RefreshMotion(SquadMember *unit);
void __fastcall Fog_RemoveBuildingCoverage(Building *building);
void __fastcall Fog_AddBuildingCoverage(Building *building);

extern const char g_buildRefreshTeamCondition[] = "team>=0 && team<TEAM_MAXTEAMS";
extern const char g_buildRefreshTeamFile[] = "D:\\Dev\\Projects\\DarkReign\\Build.c";
}

static inline void refreshOverlays(Building *building, unsigned state, unsigned palette) {
    Ovl_SetPaletteMode(building->primaryOverlay, state, palette);
    Ovl_SetPaletteMode(building->secondaryOverlay, state, palette);
    if (building->animOverlay)
        Ovl_SetPaletteMode(building->animOverlay, state, palette);
    if (building->statusOverlay)
        Ovl_SetPaletteMode(building->statusOverlay, state, palette);
}

extern "C" void __fastcall Build_RefreshTeamRelations(int team) {
    if (team < 0 || team >= 9)
        Game_Assert(6484, g_buildRefreshTeamFile, g_buildRefreshTeamCondition);

    BuildTeamIterator iterator;
    BuildTeamIterator_Start(&iterator, team, 0);
    for (;;) {
        Building *building = BuildTeamIterator_Next(&iterator);
        if (!building)
            break;
        if (Team_HasMutualRelationship(building->team, g_viewTeam, 4)) {
            switch (building->state) {
            case 9:
            case 10:
                refreshOverlays(building, 1, 10);
                break;
            default:
                refreshOverlays(building, 0, g_teamData[building->team].palette);
                break;
            }
        } else {
            refreshOverlays(building, 0, g_teamData[building->team].palette);
        }

        UnitId *attached = building->attachedUnits;
        for (int slot = 0; slot < 4; ++slot) {
            SquadMember *unit = UnitId_GetUnit(&attached[slot]);
            if (unit)
                Unit_RefreshMotion(unit);
        }
        SquadMember *unit = UnitId_GetUnit(&building->attachedUnits[4]);
        if (unit)
            Unit_RefreshMotion(unit);
        Fog_RemoveBuildingCoverage(building);
        Fog_AddBuildingCoverage(building);
    }
}

extern "C" {
extern const char retail_source_path_001faa5c[], retail_source_path_001faa8c[],
                  retail_source_path_001faac8[];
extern const char buildAnimationBuilding[] = "b";
extern const char buildAnimationMinimum[] = "animtype>=0";
extern const char buildAnimationMaximum[] = "animtype<BUILDANIM_MAX";
Overlay *__fastcall Ovl_CreateAtTile(int, int, unsigned palette, int, void *image,
                                     int xOffset, int yOffset, int tileX, int tileY);
void __fastcall Ovl_SetAnimation(Overlay *, int animation, int mode);
void __fastcall Ovl_Remove(Overlay *);
}

extern "C" int __fastcall Build_UpdateAnimation(Building *b, int animtype, int mode) {
    if (!b)
        Game_Assert(530, retail_source_path_001faa5c, buildAnimationBuilding);
    if (animtype < 0)
        Game_Assert(531, retail_source_path_001faa8c, buildAnimationMinimum);
    if (animtype >= 8)
        Game_Assert(532, retail_source_path_001faac8, buildAnimationMaximum);
    if (animtype != b->unknown44) {
        int animation = b->type->animations[animtype];
        if (animation != -1) {
            b->unknown44 = animtype;
            if (!b->animOverlay) {
                b->animOverlay = Ovl_CreateAtTile(-1, -1, g_teamData[b->team].palette, 4,
                    b->type->currentSprite, b->type->overlayOffsetX, b->type->overlayOffsetY,
                    b->tileX, b->tileY);
            }
            Ovl_SetAnimation(b->animOverlay, animation, mode);
            return 1;
        }
        if (b->animOverlay) {
            Ovl_Remove(b->animOverlay);
            b->animOverlay = 0;
        }
        b->unknown44 = -1;
        return 0;
    }
    return 1;
}

// Recovery lane DRAIN-b3fc0e1a-batch05
// Target: Dark Reign GOG 2.1.0.46 DKREIGN.EXE
// Profile: vc42-squad

struct DynamicAllocationNode {
    void *data;
    int field_04;
    int field_08;
    DynamicAllocationNode *next;
};

struct CursorEntry {
    int field_00;
    int field_04;
    int field_08;
    void *frameList;
};

struct CursorInfo {
    int frameCount;
    void *frames;
    int cursorCount;
    CursorEntry *cursors;
};

struct PartType {
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    void *sprite;
#ifdef DR_PORT_LP64
    char pad_14[120 - 24];
    void *healthExplosions;
#else
    char pad_14[0x4c];
    int healthExplosions;
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(PartType) == 128, "PartType LP64 stride");
#endif

struct PartInstance {
#ifdef DR_PORT_LP64
    char pad_00[208];
#else
    char pad_00[0xb8];
#endif
    PartInstance *next;
};

struct UnitTeamIterator {
    int data[16];
};

struct Unit {
    char pad_00[0x12c];
    int tileX;
    int tileY;
};

struct BuildingUnit {
    char pad_00[0x4c];
    int id;
};

struct BuildQueueEntry {
    int bucket;
    int buildingId;
};

struct OverlayInstance {
    int field_00;
    void *primarySprite;
    void *secondarySprite;
    char pad_0c[0x48];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_84_0[32];
#endif
    int tileX;
    int tileY;
    char pad_5c[0x0c];
    int worldX;
    int worldY;
};

extern "C" {

// External callees
void __fastcall Game_FreeSlot(void **slot);                                                  // RVA 0x262e0
void __fastcall Sprite_Release(void *sprite);                                                // RVA 0x23680
void __fastcall HealthExplosions_Clear(void *healthExplosions);                              // RVA 0x980e0
void __fastcall Save_RegisterBlock(int type, void *ptr, int tag, int size);                  // RVA 0x8e300
void __fastcall UnitTeamIterator_Start(UnitTeamIterator *iter, int team, int mask, int mode);// RVA 0x6b590
Unit *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iter);                              // RVA 0x6b6f0
void __fastcall Mapgrid_UnlinkOverlay(OverlayInstance *ovl);                                 // RVA 0x1ea20
void __fastcall Mapgrid_AddOverlay(OverlayInstance *ovl);                                    // RVA 0x1e910
void __fastcall SortDisplay_SetPosition(void *sprite, int worldX, int worldY);               // RVA 0x7c8e0

// External data
extern int g_trackedAllocationCount;                      // RVA 0x2356f4
extern DynamicAllocationNode *g_dynamicAllocationHead;    // RVA 0x235700
extern DynamicAllocationNode *g_dynamicAllocationTail;    // RVA 0x235704
extern CursorInfo g_cursorInfo;                           // RVA 0x235738
extern int parts_count;                                   // RVA 0x1e3c08
extern PartInstance *g_freePart;                          // RVA 0x1e3c0c
extern int g_allocatedPartCount;                          // RVA 0x1e3c10
extern PartType provisional_parts[600];                   // RVA 0x235748
extern int g_provisional_lineCount;                       // RVA 0x2441c0
extern int g_provisional_lineBuckets[200];                // RVA 0x2441c4
BuildQueueEntry g_buildQueueEntries[200] = {};          // RVA 0x2444e4

// RVA 0x66280 (89 B) - retail @_dr_dup_SaveBlock_FreeAllocatedBlocks@0
void __fastcall _dr_dup_SaveBlock_FreeAllocatedBlocks(void) {
    DynamicAllocationNode *node;
    for (;;) {
        if (g_dynamicAllocationHead != 0) {
            node = g_dynamicAllocationHead;
            g_dynamicAllocationHead = node->next;
            if (g_dynamicAllocationTail == node) {
                g_dynamicAllocationTail = 0;
            }
            g_trackedAllocationCount--;
        } else {
            node = 0;
        }
        if (node == 0) {
            break;
        }
        Game_FreeSlot(&node->data);
        Game_FreeSlot((void **)&node);
    }
}

// RVA 0x66e20 (110 B) - retail @provisional_sub_66e20@0
void __fastcall _dr_dup_Cursor_FreeAll(void) {
    if (g_cursorInfo.frames != 0) {
        g_cursorInfo.frameCount = 0;
        Game_FreeSlot(&g_cursorInfo.frames);
        g_cursorInfo.frames = 0;
    }
    if (g_cursorInfo.cursors != 0) {
        for (int i = 0; i < g_cursorInfo.cursorCount; i++) {
            Game_FreeSlot(&g_cursorInfo.cursors[i].frameList);
        }
        g_cursorInfo.cursorCount = 0;
        Game_FreeSlot((void **)&g_cursorInfo.cursors);
        g_cursorInfo.cursors = 0;
    }
}

// RVA 0x683b0 (109 B) - retail @provisional_sub_683b0@0
void __fastcall _dr_dup_Parts_FreeAll(void) {
    for (int i = 0; i < parts_count; i++) {
        Sprite_Release(provisional_parts[i].sprite);
        HealthExplosions_Clear(&provisional_parts[i].healthExplosions);
    }
    parts_count = 0;
    while (g_freePart != 0) {
        PartInstance *next = g_freePart->next;
        Game_FreeSlot((void **)&g_freePart);
        g_freePart = next;
        g_allocatedPartCount--;
    }
}

// RVA 0x6a190 (87 B) - retail @f_6a190@0
void __fastcall _dr_dup_Parts_RegisterSaveBlocks(void) {
    Save_RegisterBlock(1, &g_allocatedPartCount, 3, sizeof(int));
    Save_RegisterBlock(1, &parts_count, 3, sizeof(int));
    for (int i = 0; i < parts_count; i++) {
        Save_RegisterBlock(3, &provisional_parts[i], 23, sizeof(PartType));
    }
}

// RVA 0x6d580 (101 B) - retail @Unit_AnyWithinRect@24
int __fastcall Unit_AnyWithinRect(int x1, int y1, int x2, int y2, int team, int relationshipMask) {
    UnitTeamIterator iter;
    UnitTeamIterator_Start(&iter, team, relationshipMask, 6);
    Unit *unit;
    while ((unit = UnitTeamIterator_Next(&iter)) != 0) {
        if (unit->tileX >= x1 && unit->tileX <= x2 &&
            unit->tileY >= y1 && unit->tileY <= y2) {
            return 1;
        }
    }
    return 0;
}

// RVA 0x6dfb0 (110 B) - retail @_dr_dup_Unitmisc_RemoveBuildingRefs@4
void __fastcall _dr_dup_Unitmisc_RemoveBuildingRefs(BuildingUnit *building) {
    int i = 0;
    while (i < g_provisional_lineCount) {
        if (g_buildQueueEntries[i].buildingId == building->id) {
            g_provisional_lineBuckets[g_buildQueueEntries[i].bucket]--;
            for (int j = i; j < g_provisional_lineCount - 1; j++) {
                g_buildQueueEntries[j] = g_buildQueueEntries[j + 1];
            }
            g_provisional_lineCount--;
        } else {
            i++;
        }
    }
}

// RVA 0x771e0 (90 B) - retail @Ovl_SetTilePosition@12 (provisional_sub_771e0)
void __fastcall Ovl_SetTilePosition(OverlayInstance *ovl, int tileX, int tileY) {
    if (ovl != 0) {
        Mapgrid_UnlinkOverlay(ovl);
        ovl->tileX = tileX;
        ovl->tileY = tileY;
        ovl->worldX = tileX * 24;
        ovl->worldY = tileY * 24;
        SortDisplay_SetPosition(ovl->primarySprite, ovl->worldX, ovl->worldY);
        if (ovl->secondarySprite != 0) {
            SortDisplay_SetPosition(ovl->secondarySprite, ovl->worldX, ovl->worldY);
        }
        Mapgrid_AddOverlay(ovl);
    }
}

} // extern "C"

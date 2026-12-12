// Clean-room recovery of 5 standalone units in GOG 2.1.0.46 DKREIGN.EXE:
//   - 0x66e20 (110 B): Cursor_FreeAll (queue: @provisional_sub_66e20@0)
//   - 0x683b0 (109 B): Parts_FreeAll (queue: @provisional_sub_683b0@0)
//   - 0x6a190 ( 87 B): Parts_RegisterSaveBlocks (queue: @f_6a190@0)
//   - 0x896a0 (107 B): Ai_BuildingCommenced (Ai.c)
//   - 0x89710 (105 B): Ai_BuildingCompleted (Ai.c)

#include "retail_strings.h"
#include "save.h"
#include "team_data.h"

struct CursorEntry {
    unsigned char unknown00[0x0c];
    void *frameList;
};

struct CursorInfo {
    int frameCount;
    void *frames;
    int cursorCount;
    CursorEntry *cursors;
};

struct PartSlotRecord {
    unsigned char unknown00[0x10];
    void *sprite;
#ifdef DR_PORT_LP64
    unsigned char unknown14[120 - 24];
#else
    unsigned char unknown14[0x4c];
#endif
    void *healthExplosions;
};
#ifdef DR_PORT_LP64
static_assert(sizeof(PartSlotRecord) == 128, "PartSlotRecord LP64 stride");
#endif

struct PartInstance {
#ifdef DR_PORT_LP64
    unsigned char unknown00[208];
#else
    unsigned char unknown00[0xb8];
#endif
    PartInstance *next;
};

struct AiBuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[632];
#else
    unsigned char unknown00[0x238];
#endif
    unsigned short prereqId;
};

struct AiBuilding {
    AiBuildingType *type;
#ifdef DR_PORT_LP64
    unsigned char unknown08[144 - 8];
    int id;                     // LP64: 144
    unsigned char pad148[4];
    int team;                   // LP64: 152
    unsigned char unknown156[1128 - 156];
    int aiField26c;             // LP64: 1128 (matches aibuild_update_team.cpp)
    int aiField270;             // LP64: 1132
#else
    unsigned char unknown04[0x48];
    int id;
    int team;
    unsigned char unknown54[0x218];
    int aiField26c;
    int aiField270;
#endif
};

struct AiBuilderUnit {
#ifdef DR_PORT_LP64
    unsigned char unknown00[660];
    int aiField1fc;             // LP64: 660 (buildCost)
    unsigned char unknown664[676 - 664];
    int aiField204;             // LP64: 676 (buildResult)
#else
    unsigned char unknown00[0x1fc];
    int aiField1fc;
    int unknown200;
    int aiField204;
#endif
};

#ifdef DR_PORT_LP64
static_assert(__builtin_offsetof(AiBuilding, id) == 144, "LP64 Building::id");
static_assert(__builtin_offsetof(AiBuilding, team) == 152, "LP64 Building::team");
static_assert(__builtin_offsetof(AiBuilding, aiField26c) == 1128, "LP64 Building::choice");
static_assert(__builtin_offsetof(AiBuilding, aiField270) == 1132, "LP64 Building::value");
static_assert(__builtin_offsetof(AiBuilderUnit, aiField1fc) == 660, "LP64 SquadMember::buildCost");
static_assert(__builtin_offsetof(AiBuilderUnit, aiField204) == 676, "LP64 SquadMember::buildResult");
#endif

extern "C" {
void __fastcall Game_FreeSlot(void **slot);                         // RVA 0x262e0
void __fastcall Sprite_Release(void *sprite);                       // RVA 0x23680
void __fastcall HealthExplosions_Clear(void *explosions);           // RVA 0x980e0
void __cdecl Game_Report(int category, const char *format, ...);    // RVA 0x61c90
void __fastcall Aibuild_CompletePendingUnit(int team, int prereqId);// RVA 0x4a4f0
void __fastcall AiParts_AddBuilding(AiBuilding *building);          // RVA 0x58250

extern CursorInfo g_cursorInfo;                                     // RVA 0x235738
extern int parts_count;                                             // RVA 0x1e3c08
extern PartInstance *g_freePart;                                    // RVA 0x1e3c0c
extern int g_allocatedPartCount;                                    // RVA 0x1e3c10
extern PartSlotRecord provisional_parts[600];                       // RVA 0x235748

extern const char *g_reportFile;                                    // RVA 0x327608
extern int g_reportLine;                                            // RVA 0x32772c
extern char g_aiBuildingCommencedFile[];                            // RVA 0x1ec324
extern char g_aiBuildingCommencedFmt[];                             // RVA 0x1ec344
extern char g_aiBuildingCompletedFile[];                            // RVA 0x1ec370
extern char g_aiBuildingCompletedFmt[];                             // RVA 0x1ec390
}

// GOG 2.1.0.46 DKREIGN.EXE [0x66e20, 0x66e8e) (110 B)
// Queue symbol: @provisional_sub_66e20@0
extern "C" void __fastcall Cursor_FreeAll() {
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

// GOG 2.1.0.46 DKREIGN.EXE [0x683b0, 0x6841d) (109 B)
// Queue symbol: @provisional_sub_683b0@0
extern "C" void __fastcall Parts_FreeAll() {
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

// GOG 2.1.0.46 DKREIGN.EXE [0x6a190, 0x6a1e7) (87 B)
// Queue symbol: @f_6a190@0
extern "C" void __fastcall Parts_RegisterSaveBlocks() {
    PartSlotRecord *part = provisional_parts;
    Save_RegisterBlock(1, &g_allocatedPartCount, 3, sizeof(int));
    Save_RegisterBlock(1, &parts_count, 3, sizeof(int));
    for (int i = 0; i < parts_count; i++, part++) {
        Save_RegisterBlock(3, part, 0x17, sizeof(PartSlotRecord));
    }
}

// GOG 2.1.0.46 DKREIGN.EXE [0x896a0, 0x8970b) (107 B)
// Source: D:\Dev\Projects\DarkReign\Ai.c
extern "C" void __fastcall Ai_BuildingCommenced(AiBuilding *building, AiBuilderUnit *builder) {
    if (g_teamData[building->team].type == 2) {
        g_reportFile = DR_STR(g_aiBuildingCommencedFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 971;
        Game_Report(
            0x100,
            DR_STR(g_aiBuildingCommencedFmt, "AI_BuildingCommenced Team %d Building %d\n"),
            building->team,
            building->id);
        building->aiField26c = builder->aiField204;
        building->aiField270 = builder->aiField1fc;
    }
}

// GOG 2.1.0.46 DKREIGN.EXE [0x89710, 0x89779) (105 B)
// Source: D:\Dev\Projects\DarkReign\Ai.c
extern "C" void __fastcall Ai_BuildingCompleted(AiBuilding *building) {
    if (g_teamData[building->team].type == 2) {
        g_reportFile = DR_STR(g_aiBuildingCompletedFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 996;
        Game_Report(
            0x100,
            DR_STR(g_aiBuildingCompletedFmt, "AI_BuildingCompleted Team %d Building %d\n"),
            building->team,
            building->id);
        Aibuild_CompletePendingUnit(building->team, building->type->prereqId);
        AiParts_AddBuilding(building);
    }
}

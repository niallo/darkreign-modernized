#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x68ea0 (781 bytes): @UnitPart_Update@4
// Original source: D:\Dev\Projects\DarkReign\Parts.c (lines 260-261, 412-413, 957-958, 1727-1728, 1815-1843).

struct Sprite;
struct SortDisplayElement;

struct PartTypeUpdateView {
#ifdef DR_PORT_LP64
    unsigned char unknown00[116];
#else
    unsigned char unknown00[0x5c];
#endif
    int resetInterval;
};

struct PartActionState {
    int state;
    unsigned direction;
    unsigned char payload[0x1c];
};

struct PartDrawInfo {
    Sprite *sprite;
    int moveAnim;
    int idleAnim;
};

struct PartPosition {
    int x;
    int y;
};

struct UnitPartUpdateView {
    PartTypeUpdateView *type;
    int id;
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_current[32];
#endif
    PartActionState current;
    PartActionState pending;
    PartDrawInfo dinfo;          // arm64: 120
    unsigned char unknown5c[0x08];
    SortDisplayElement *display; // arm64: 144
    int resetCounter;            // arm64: 152
    unsigned char unknown6c[0x08];
    int frameFixed;              // arm64: 164
    unsigned char unknown78[0x08];
    unsigned direction;          // arm64: 176
    unsigned lastTurnTick;       // arm64: 180
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __cdecl Game_Report(int level, const char *message, ...);
void __fastcall provisional_sub_69b00(UnitPartUpdateView *part);
void __fastcall Anim_Start(UnitPartUpdateView *part, int anim, int speed, int loop);
int __fastcall turnPart(UnitPartUpdateView *part, unsigned wanted);
void __fastcall UnitPart_UpdateFiring(UnitPartUpdateView *part);
int __fastcall Sprite_GetFrameCount(const Sprite *sprite);
void __fastcall UnitPart_GetPosition(UnitPartUpdateView *part, PartPosition *out);
void __fastcall SortDisplay_SetFrame(SortDisplayElement *display, int frame);
void __fastcall SortDisplay_SetPosition(SortDisplayElement *display, int x, int y);

extern unsigned g_gameTick;
extern const char *g_reportFile;
extern int g_reportLine;

extern const char retail_source_path_001e4cb8[];
extern const char retail_source_path_001e4cdc[];
extern const char retail_source_path_001e43bc[];
extern const char retail_source_path_001e43e8[];
extern const char drawCondition1727[];
extern const char drawFile1727[];
extern const char drawCondition1728[];
extern const char drawFile1728[];
extern const char retail_source_path_001e4184[];
extern const char retail_source_path_001e41b4[];
extern const char g_partGetFrameCondition[];
extern const char g_partGetFrameFile[];
extern const char g_partGetFrameSpriteCondition[];
extern const char g_partGetFrameSpriteFile[];

extern const char g_partUpdatePartCondition[];
extern const char g_partUpdateUnhandledCase[];
extern const char g_partUpdateMovePartCondition[];
extern const char g_partUpdateMoveTypeCondition[];
extern const char g_partUpdateDisplayPartCondition[];
extern const char g_partUpdateDisplayCondition[];
}

static inline void stopPartMoveAnim(UnitPartUpdateView *p) {
    if (!p)
        DR_ASSERT_FILE_AT(1727, drawFile1727, "D:\\Dev\\Projects\\DarkReign\\Parts.c", drawCondition1727, "p");
    if (!p->type)
        DR_ASSERT_FILE_AT(1728, drawFile1728, "D:\\Dev\\Projects\\DarkReign\\Parts.c", drawCondition1728, "p->type");
    if (p->dinfo.idleAnim == -1)
        Anim_Start(p, p->dinfo.moveAnim, 0x10000, 0);
    else
        Anim_Start(p, p->dinfo.idleAnim, 0x10000, 1);
}

static inline int updatePartTurnOrMove(UnitPartUpdateView *p) {
    if (!p)
        DR_ASSERT_FILE_AT(957, retail_source_path_001e43bc, "D:\\Dev\\Projects\\DarkReign\\Parts.c", g_partUpdateMovePartCondition, "p");
    if (!p->type)
        DR_ASSERT_FILE_AT(958, retail_source_path_001e43e8, "D:\\Dev\\Projects\\DarkReign\\Parts.c", g_partUpdateMoveTypeCondition, "p->type");
    if ((p->current.state != 1 || p->current.direction != p->direction || p->lastTurnTick >= g_gameTick - 1) && p->pending.state == 0) {
        if (p->current.state == 1)
            Anim_Start(p, p->dinfo.moveAnim, 0x10000, 1);
        turnPart(p, p->current.direction);
        return 1;
    }
    if (p->current.state == 1)
        stopPartMoveAnim(p);
    return 0;
}

static inline int getPartDisplayFrame(UnitPartUpdateView *p) {
    if (!p)
        DR_ASSERT_FILE_AT(260, g_partGetFrameFile, "D:\\Dev\\Projects\\DarkReign\\Parts.c", g_partGetFrameCondition, "p");
    if (!p->dinfo.sprite)
        DR_ASSERT_FILE_AT(261, g_partGetFrameSpriteFile, "D:\\Dev\\Projects\\DarkReign\\Parts.c", g_partGetFrameSpriteCondition, "p->dinfo.sprite");
    int frame = p->frameFixed >> 16;
    int maxFrame = Sprite_GetFrameCount(p->dinfo.sprite) - 1;
    if (frame <= 0)
        frame = 0;
    return maxFrame < frame ? maxFrame : frame;
}

static inline void syncPartDisplay(UnitPartUpdateView *p) {
    if (!p)
        DR_ASSERT_FILE_AT(412, retail_source_path_001e4184, "D:\\Dev\\Projects\\DarkReign\\Parts.c", g_partUpdateDisplayPartCondition, "p");
    if (!p->display)
        DR_ASSERT_FILE_AT(413, retail_source_path_001e41b4, "D:\\Dev\\Projects\\DarkReign\\Parts.c", g_partUpdateDisplayCondition, "p->display");
    int frame = getPartDisplayFrame(p);
    PartPosition pos;
    UnitPart_GetPosition(p, &pos);
    SortDisplay_SetFrame(p->display, frame);
    SortDisplay_SetPosition(p->display, pos.x, pos.y);
}

extern "C" void __fastcall UnitPart_Update(UnitPartUpdateView *p) {
    if (!p)
        DR_ASSERT_FILE_AT(1815, retail_source_path_001e4cb8, "D:\\Dev\\Projects\\DarkReign\\Parts.c", g_partUpdatePartCondition, "p");

    provisional_sub_69b00(p);

    switch (p->current.state) {
    case 0:
        if (--p->resetCounter <= 0)
            p->resetCounter = p->type->resetInterval;
        break;
    case 1:
        if (updatePartTurnOrMove(p))
            break;
        p->current = p->pending;
        p->resetCounter = 0;
        p->pending.state = 0;
        break;
    case 2:
        UnitPart_UpdateFiring(p);
        break;
    case 3:
        if (updatePartTurnOrMove(p))
            break;
        // fall through
    case 4:
        p->current = p->pending;
        p->resetCounter = 0;
        p->pending.state = 0;
        break;
    default:
        g_reportFile = DR_STR(retail_source_path_001e4cdc, "D:\\Dev\\Projects\\DarkReign\\Parts.c");
        g_reportLine = 1843;
        Game_Report(1, DR_STR(g_partUpdateUnhandledCase, "Unhandled case"));
        break;
    }

    syncPartDisplay(p);
}

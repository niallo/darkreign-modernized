#include "game_report.h"

// Provisional six-word node layout, inferred only from this GOG routine.
// No original type or function name is asserted.
struct BlipNode55ae0 {
    int form;
    int field04;
    int field08;
    int field0c;
    int field10;
    BlipNode55ae0 *next;
};
extern "C" {
void *__fastcall Game_Allocate(unsigned size);
BlipNode55ae0 *provisional_blip_head = {};
extern const char provisional_blip_source[];
extern const char provisional_blip_bad_form[];

BlipNode55ae0 *__fastcall provisional_sub_55ae0(int form)
{
    if (form < 0 || form >= 1) {
        g_reportFile = provisional_blip_source;
        g_reportLine = 158;
        Game_Report(1, provisional_blip_bad_form, form);
        return 0;
    }
    BlipNode55ae0 *node = (BlipNode55ae0 *)Game_Allocate(sizeof(BlipNode55ae0));
    if (!node)
        return 0;
    node->form = form;
    if (form == 0) {
        node->field04 = 31754;
        node->field08 = 10;
        node->field0c = 100;
        node->field10 = 1;
    }
    node->next = provisional_blip_head;
    provisional_blip_head = node;
    return node;
}
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x55c40,0x55c88).
// Provisional identity and layout: only offsets 0 and 0x0c are used here.
// Assertion text names btype and BF_CIRCLE, but original C types are unknown.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char retail_source_path_001db3a0[];
extern const char retail_source_path_001db3e0[];
extern const char provisional_condition_1db398[];
extern const char provisional_condition_1db3c4[];
void __fastcall provisional_sub_55c40(BlipNode55ae0 *p, int value)
{
    if (!p) Game_Assert(220, retail_source_path_001db3a0, provisional_condition_1db398);
    if (p->form != 0) Game_Assert(221, retail_source_path_001db3e0, provisional_condition_1db3c4);
    if (value <= 1) value = 1;
    p->field0c = value;
}
}

// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x55c90, 0x55cd8).
// Provisional identity and layout: only accessed 32-bit slots are established.
// Caller RVA 0x62d98 supplies a pointer in ECX and signed value in EDX.
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
extern char retail_source_path_001db40c[], retail_source_path_001db44c[];
extern char provisional_condition_1db404[], provisional_condition_1db430[];

void __fastcall provisional_blip_55c90(BlipNode55ae0 *p, int value) {
    if (!p) Game_Assert(230, retail_source_path_001db40c, provisional_condition_1db404);
    if (p->form != 0) Game_Assert(231, retail_source_path_001db44c, provisional_condition_1db430);
    if (value <= 1) value = 1;
    p->field10 = value;
}
}

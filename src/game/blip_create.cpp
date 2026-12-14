#include "battle_camera.h"
// Provisional layouts and name, inferred from GOG 2.1.0.46 RVA 0x55ce0.
// Only the accessed offsets are established; original names remain unknown.
struct ProvisionalDefinition {
    int mode;
    int unknown04;
    int initial;
    int rate;
    int count;
};
struct ProvisionalBlip {
    ProvisionalDefinition *definition;
    unsigned char expired;
    float value;
    int x, y, count;
    ProvisionalBlip *previous, *next;
};
extern "C" {
void *__fastcall Game_Allocate(unsigned int);
void __fastcall Game_Assert(int, const char *, const char *);
extern char blipRecordCreateCondition[], blipRecordCreateFile[];
extern ProvisionalBlip *blipRecordCreateHead;
extern int blipRecordCreateX, blipRecordCreateY;
int __fastcall provisional_sub_55ce0(ProvisionalDefinition *definition, int x, int y) {
    if (!definition) Game_Assert(244, blipRecordCreateFile, blipRecordCreateCondition);
    ProvisionalBlip *p = (ProvisionalBlip *)Game_Allocate(sizeof(ProvisionalBlip));
    if (!p) return 0;
    p->definition = definition;
    p->expired = 0;
    if (p->definition->mode == 0) {
        p->value = (float)p->definition->initial;
        p->x = x;
        p->y = y;
        p->count = p->definition->count;
    }
    p->next = blipRecordCreateHead;
    p->previous = 0;
    blipRecordCreateHead = p;
    if (p->next) p->next->previous = p;
    blipRecordCreateX = x;
    blipRecordCreateY = y;
    BattleRecordAlert(x, y);
    return 1;
}
}

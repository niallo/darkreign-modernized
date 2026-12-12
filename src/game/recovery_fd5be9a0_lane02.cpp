// GOG 2.1.0.46 DKREIGN.EXE; vc42-squad. Names describe recovered
// operations, not proven original spellings. Queue/RVA provenance below.
#include "genllist_types.h"
#include "unit_state.h"

struct ListOwner { GenList *list; };
struct WeaponRecord;
struct Projectile;
struct WorldMark;
// Same layout as src/swave_register_save.cpp; shared header promotion is
// outside this worker's allowed file scope.
struct WorldMarkSet {
    WorldMarkSet *next, *previous;
    WorldMark *marks;
    double angle;
    unsigned speed, x, y;
    int reach, stepX, stepY;
    Projectile *projectile;
    short spacing;
    unsigned char count, capacity;
};
struct MessageSoundState { int handle, sample, channel, active; };
struct MessageSound { MessageSoundState sound; MessageSound *next; };
struct MessageBlip;
// Matches src/gamemsg_create_definition.cpp.
struct MessageDefinition {
    char name[64];
    int timingMode;
    MessageSound *sounds;
    unsigned char queueSound;
    int soundType;
    unsigned char useMultilingualString;
    MessageBlip *blip;
    char text[256];
    int delay;
    unsigned lastPlayedTime;
    MessageDefinition *next;
};
extern "C" {
extern int g_inputResult; // existing binding RVA 0x21a678
extern WeaponRecord *weaponRecords[]; // existing binding RVA 0x21b5d0
extern unsigned char g_reportMonochrome; // existing binding RVA 0x32771b
extern unsigned long g_reportStartTick; // existing binding RVA 0x327604
extern float g_mathZero; // proposed read-only constant binding RVA 0x1b2268
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Sound_ResetState(MessageSoundState *state);
int __fastcall Key_GetModifiers(void);

// provisional_sub_359d0, RVA 0x359d0: list count at +0x0c.
int __fastcall ListOwner_GetCount(ListOwner *owner) { return owner->list->count; }
// provisional_sub_45610 and provisional_sub_45620: HRESULT, signed success.
int __fastcall Input_GetResult(void) { return g_inputResult; }
int __fastcall Input_IsSuccessful(void) { return g_inputResult >= 0; }
// provisional_sub_50730: returns the first record, not the array address.
WeaponRecord *__fastcall Weapon_GetFirstRecord(void) { return weaponRecords[0]; }
// @provisional_54fb0@4: save dispatch tag 0x3e (SWave).
void __fastcall Swave_RegisterRecordPointers(WorldMarkSet *wave) {
    Save_RegisterPointer(&wave->next, wave->next, 0x3e);
    Save_RegisterPointer(&wave->previous, wave->previous, 0x3e);
    Save_RegisterPointer(&wave->marks, wave->marks, 0x3f);
    Save_RegisterPointer(&wave->projectile, wave->projectile, 0x1a);
}
// provisional_sub_584d0: shared Unit +0x1ec squad field.
Squad *__fastcall Unit_GetSquad(Unit *unit) { return unit->squad; }
// provisional_sub_5b8f0: x87 single load from retail readonly zero.
float __fastcall Math_GetZero(void) { return g_mathZero; }
// provisional_sub_62360: zero-extend the complete byte, without bool coercion.
unsigned __fastcall Report_GetMonochrome(void) { return g_reportMonochrome; }
// provisional_sub_62370: reset the report time origin.
void __fastcall Report_ResetStartTick(void) { g_reportStartTick = timeGetTime(); }
// provisional_sub_628e0: allocation failure returns null; initializer then link.
MessageSound *__fastcall Gamemsg_CreateSound(void) {
    MessageSound *sound = (MessageSound *)Game_Allocate(sizeof(MessageSound));
    if (!sound) return 0;
    Sound_ResetState(&sound->sound);
    sound->next = 0;
    return sound;
}
// provisional_sub_62b10: clamp signed delay to zero.
void __fastcall Gamemsg_SetDelay(MessageDefinition *message, int delay) {
    if (delay <= 0) delay = 0;
    message->delay = delay;
}
// provisional_sub_64220: no-argument tail forwarding to key modifier query.
int __fastcall Gamemsg_GetKeyModifiers(void) { return Key_GetModifiers(); }
}

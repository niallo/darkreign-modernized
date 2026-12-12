// LP64 override for src/igievnt_on_trail_execute_button.cpp (RVA 0xb7590).
// Uses LP64 UnitType offset 348 (0x15c) for ackSounds/responseSounds.

#include <string.h>
#include "retail_strings.h"

struct provisional_SoundRecord {
    int unknown00;
    int value04;
    int unknown08;
    int unknown0c;
};

struct UnitSoundSet {
    int count;
    provisional_SoundRecord entries[4];
};

struct TrailUnitTypeView {
#ifdef DR_PORT_LP64
    unsigned char pad00[348];
#else
    unsigned char pad00[0x14c];
#endif
    UnitSoundSet ackSounds;
};

struct TrailUnitView {
    TrailUnitTypeView *type;
    int id;
};

struct TrailWaypointView {
    int kind;
    int param;
    int x;
    int y;
    TrailWaypointView *next;
    TrailWaypointView *previous;
};

struct TrailListView {
    TrailWaypointView *head;
    TrailWaypointView *tail;
};

int __fastcall provisional_Sound_033a00(provisional_SoundRecord *entry, int unitId);

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall IgiZone_Invalidate(int zoneId);
void __fastcall provisional_sub_56590(TrailListView *trail);
int __fastcall provisional_sub_56630(TrailListView *trail, int a2, int a3, int a4, int a5);
void __fastcall Gamemsg_Play(void *effect);
int __fastcall Random_NextClockSeeded(int range);
void __fastcall f_ade00(int mode);
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int param);
void __fastcall Orders_QueueTrail(int team, void *selectedUnits, TrailListView *trail);
void __fastcall provisional_Orders_c_routine_at_0xd1d20(int team, void *selectedUnits, int mode);

int __fastcall ListBox_GetSelectedItem(void *listBox, char **outText, void *outData1, int *outItemId);
int __fastcall ListBox_SetSelectedIndex(void *listBox, int index);
void __fastcall Orders_QueueGlobalTrail(int team, void *selectedUnits, int trailNum, int mode);

extern const char g_igiEvntAssertFileLine144[];
extern const char g_igiEvntAssertFileLine150[];
extern const char g_igiEvntAssertFileLine152[];
extern const char g_igiEvntAssertFileLine169[];

extern const char g_igiAssertCondSoundSet[];
extern const char g_igiAssertCondSoundSetCount[];
extern const char g_igiAssertCondSoundPlayNum[];
extern const char g_igiAssertCondUnit[];

extern unsigned char g_igiSelectedUnits[];
extern TrailUnitView *g_igiSelectedUnit;
extern int g_igiTrailMode;
extern TrailWaypointView *g_igiSelectedWaypoint;
extern int g_igiSelectedTrailIndex;
extern TrailListView g_igiPendingTrail;
extern int g_viewTeam;

extern void *g_igiTrailErrorEffect;
extern const char *g_igiDefaultTrailName;
extern void *g_igiTrailListBox;
extern char g_igiTrailNameBuf[];
extern int g_igiSelectedGlobalTrailNum;
}

static inline void PlayUnitSoundSet(UnitSoundSet *s, int unitId)
{
    if (!s) {
        DR_ASSERT_FILE_AT(
            144,
            g_igiEvntAssertFileLine144,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondSoundSet,
            "s");
    }
    if (s->count > 0) {
        if (s->count > 4) {
            DR_ASSERT_FILE_AT(
                150,
                g_igiEvntAssertFileLine150,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiAssertCondSoundSetCount,
                "s->count <= UNITTYPE_MAXSNDSET");
        }
        int playnum = Random_NextClockSeeded(s->count);
        if (!(playnum < s->count && playnum >= 0)) {
            DR_ASSERT_FILE_AT(
                152,
                g_igiEvntAssertFileLine152,
                "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
                g_igiAssertCondSoundPlayNum,
                "playnum < s->count && playnum >= 0");
        }
        provisional_Sound_033a00(&s->entries[playnum], unitId);
    }
}

static inline void PlayUnitAckSound(TrailUnitView *u)
{
    if (!u) {
        DR_ASSERT_FILE_AT(
            169,
            g_igiEvntAssertFileLine169,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondUnit,
            "u");
    }
    PlayUnitSoundSet(&u->type->ackSounds, u->id);
}

extern "C" void __fastcall IgiEvnt_OnTrailExecuteButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x3e, event, 0) != 1) {
        return;
    }

    if (g_igiSelectedTrailIndex != -1) {
        if (g_igiSelectedUnit) {
            PlayUnitAckSound(g_igiSelectedUnit);
            Orders_QueueGlobalTrail(g_viewTeam, g_igiSelectedUnits, g_igiSelectedGlobalTrailNum, g_igiTrailMode);
        } else {
            Gamemsg_Play(g_igiTrailErrorEffect);
        }
    } else {
        if (g_igiSelectedUnit) {
            TrailListView *trail = provisional_sub_56630(&g_igiPendingTrail, 0, 0, 0, 0) ? &g_igiPendingTrail : 0;
            if (trail && trail->head) {
                Orders_QueueTrail(g_viewTeam, g_igiSelectedUnits, trail);
                g_igiSelectedWaypoint = 0;
                provisional_sub_56590(&g_igiPendingTrail);
                ListBox_SetSelectedIndex(g_igiTrailListBox, -1);
                g_igiSelectedTrailIndex = ListBox_GetSelectedItem(g_igiTrailListBox, 0, 0, &g_igiSelectedGlobalTrailNum);
                if (g_igiSelectedTrailIndex == -1) {
                    strcpy(g_igiTrailNameBuf, g_igiDefaultTrailName);
                } else {
                    char *trailName;
                    if (ListBox_GetSelectedItem(g_igiTrailListBox, &trailName, 0, 0) != -1) {
                        strcpy(g_igiTrailNameBuf, trailName);
                    }
                }
                IgiZone_Invalidate(0x42);
            }
            PlayUnitAckSound(g_igiSelectedUnit);
            provisional_Orders_c_routine_at_0xd1d20(g_viewTeam, g_igiSelectedUnits, g_igiTrailMode);
        } else {
            Gamemsg_Play(g_igiTrailErrorEffect);
        }
    }

    f_ade00(0);
}

#include "dr_types.h"
#include "projectile_layout.h"
#include "part_type.h"
#include <string.h>
#include "explosion.h"
#include "sortdisp.h"
#include "unit.h"
#include "unit_id.h"

static inline void scaleInto(AimVector &out, const AimVector &value, float factor) {
    out.x = value.x * factor;
    out.y = value.y * factor;
}
struct SpriteFrameOffsets { unsigned char x, y, value; };

extern "C" {
Projectile *g_projectileActiveHead = 0;
Projectile *g_projectileFreeHead = 0;
int g_projectileNextId = 0;
extern int g_viewTeam;
extern void *g_projectileEffect1, *g_projectileEffect2;
extern const char *g_errorFile;
extern int g_errorLine;
void Game_Assert(int, const char *, const char *);
unsigned __cdecl Game_Error(int, const char *, ...);
void *Game_Allocate(unsigned);
int UnitPart_GetSpriteFrame(UnitPart *);
int UnitPart_GetSpriteDirection(UnitPart *);
void UnitPart_GetPosition(UnitPart *, AimPoint *);
Sprite *UnitPart_GetSprite(UnitPart *);
void Sprite_ReadFrameOffsets(Sprite *, int, int, int, SpriteFrameOffsets *);
double __fastcall AimVector_Length(const AimVector *);
void setupMode2(Projectile *);
void setupMode3(Projectile *);
void Effect_PlayAt(void *, int, int);
void Gamemsg_Play(void *);
void notifyOwner(SquadMember *, int);
int AnimIterator_Initialize(AnimIterator *, AnimType *);
int Sprite_GetRotationCount(Sprite *);
SortDisplayElement *SortDisplay_Create(Sprite *, SortDisplayElement *, int, int, int, int, int, unsigned, unsigned);
void SortDisplay_GetPosition(SortDisplayElement *, int *, int *);
int Fog_IsTileRectVisible(int, int, int, int, int);
void SortDisplay_Show(SortDisplayElement *);
void SortDisplay_Hide(SortDisplayElement *);
Sprite *SortDisplay_GetSprite(SortDisplayElement *);
int SortDisplay_GetPalette(SortDisplayElement *);
int SortDisplay_GetFrame(SortDisplayElement *);
int SortDisplay_GetDirection(SortDisplayElement *);
int Explosion_Create(ExplosionId *, ExplosionType *, UnitPart *, int, int, int, int, int, Sprite *);
void IgiEvent_PlayPositionalSound(char *, int, int, int);
void initializeShot(Projectile *);
}

extern "C" const char weaponCondition1549[] = "projectileid";
extern "C" const char weaponFile1549[] = "D:\\Dev\\Projects\\DarkReign\\Weapon.c";
extern "C" const char weaponCondition1550[] = "wtype";
extern "C" const char weaponFile1550[] = "D:\\Dev\\Projects\\DarkReign\\Weapon.c";
extern "C" const char weaponCondition1551[] = "target";
extern "C" const char weaponFile1551[] = "D:\\Dev\\Projects\\DarkReign\\Weapon.c";
extern "C" const char weaponCondition1552[] = "ownerpart";
extern "C" const char weaponFile1552[] = "D:\\Dev\\Projects\\DarkReign\\Weapon.c";
extern "C" const char g_projectileAllocFile[] = "D:\\Dev\\Projects\\DarkReign\\Weapon.c";
extern "C" const char g_projectileAllocMessage[] = "Couldn't allocate a projectile";
extern "C" const char weaponCondition2018[] = "pid";
extern "C" const char weaponFile2018[] = "D:\\Dev\\Projects\\DarkReign\\Weapon.c";

#define CHECK(line, value) do { \
    if (!(value)) Game_Assert(line, weaponFile##line, weaponCondition##line); \
} while (0)

static inline Projectile *allocateProjectile() {
    Projectile *p;
    if (g_projectileFreeHead) {
        p = g_projectileFreeHead;
        g_projectileFreeHead = p->next;
    } else {
        p = static_cast<Projectile *>(Game_Allocate(sizeof(*p)));
        if (!p) {
            g_errorFile = g_projectileAllocFile;
            g_errorLine = 121;
            Game_Error(3, g_projectileAllocMessage);
        }
    }
    memset(p, 0, sizeof(*p));
    return p;
}

static inline void notifyProjectileOwner(Projectile *p) {
    if (UnitId_IsValid(&p->owner))
        notifyOwner(p->owner.unit, 0);
}

static inline void setMuzzlePosition(Projectile *p, UnitPart *part) {
    int rotation;
    int frame = UnitPart_GetSpriteFrame(part);
    rotation = UnitPart_GetSpriteDirection(part);
    AimPoint pos;
    UnitPart_GetPosition(part, &pos);
    Sprite *sprite = UnitPart_GetSprite(part);
    SpriteFrameOffsets base, muzzle;
    Sprite_ReadFrameOffsets(sprite, 0, frame, rotation, &base);
    Sprite_ReadFrameOffsets(sprite, 2, frame, rotation, &muzzle);
    p->position.x = float(muzzle.x - base.x + pos.x);
    p->position.y = float(muzzle.y - base.y + pos.y);
}

extern "C" int Projectile_Create(ProjectileId *ref, WeaponDefinition *weapon, ProjectileTarget *target, UnitPart *part) {
    CHECK(1549, ref);
    CHECK(1550, weapon);
    CHECK(1551, target);
    CHECK(1552, part);
    Projectile *p = allocateProjectile();
    SquadMember *owner = part->owner;
    p->id = g_projectileNextId++;
    CHECK(2018, ref);
    ref->id = p->id;
    ref->object = p;
    p->weapon = weapon;
    p->team = owner->teamIndex;
    p->field7c = 0;
    UnitId_Set(&p->owner, owner);
    setMuzzlePosition(p, part);
    memcpy(&p->target, target, 32);
    if (Target_IsValid(&p->target)) {
        AimPoint dest;
        Target_GetPosition(&p->target, &dest);
        p->destination.x = float(dest.x);
        p->destination.y = float(dest.y);
    }
    p->speed = weapon->speed;
    p->field78 = weapon->field80;
    if (p->position.x == p->destination.x && p->position.y == p->destination.y) {
        p->direction = 0;
        p->normal.x = 0;
        p->normal.y = 0;
        p->velocity.x = 0;
        p->velocity.y = 0;
        p->remaining = 0;
    } else {
        AimVector delta;
        delta.x = p->destination.x - p->position.x;
        delta.y = p->destination.y - p->position.y;
        float distance = AimVector_Length(&delta);
        float inv = 1.0f / distance;
        p->direction = AimVector_Direction(&delta);
        int mode = p->weapon->mode;
        if (mode == 0) {
            scaleInto(p->normal, delta, inv);
            p->velocity.x = p->speed * p->normal.x;
            p->velocity.y = p->speed * p->normal.y;
            p->remaining = distance < p->weapon->range ? distance : p->weapon->range;
        } else if (mode == 1) {
            float scale = p->speed * inv;
            p->velocity.x = delta.x * scale;
            p->velocity.y = delta.y * scale;
            p->remaining = p->weapon->range;
        } else if (mode == 2) {
            Target_Clear(&p->target);
            setupMode2(p);
        } else if (mode == 3) {
            Target_Clear(&p->target);
            setupMode3(p);
            Effect_PlayAt(g_projectileEffect1, int(p->position.x), int(p->position.y));
            Gamemsg_Play(g_projectileEffect2);
            notifyProjectileOwner(p);
        }
    }
    if (p->weapon->mode == 5)
        notifyProjectileOwner(p);
    if (weapon->animation && AnimIterator_Initialize(&p->animation, weapon->animation)) {
        Sprite *image = p->animation.sprite;
        int direction = p->direction;
        int last = Sprite_GetRotationCount(image) - 1;
        if (last >= direction)
            last = direction;
        if (last <= 0)
            last = 0;
        p->display = SortDisplay_Create(image, 0, p->team, p->animation.spriteFrame, last,
                                        int(p->position.x), int(p->position.y), 6, 0);
        int x, y;
        int team = g_viewTeam;
        SortDisplay_GetPosition(p->display, &x, &y);
        x = (x + 12) / 24;
        y = (y + 12) / 24;
        if (Fog_IsTileRectVisible(x, y, x+2, y+2, team))
            SortDisplay_Show(p->display);
        else
            SortDisplay_Hide(p->display);
    } else {
        p->display = 0;
    }
    if (part && part->display && weapon->effect) {
        SortDisplayElement *display = part->display;
        AimPoint loc;
        SortDisplay_GetPosition(display, &loc.x, &loc.y);
        Sprite *image = SortDisplay_GetSprite(display);
        int palette = SortDisplay_GetPalette(display);
        int frame = SortDisplay_GetFrame(display);
        int dir = SortDisplay_GetDirection(display);
        ExplosionId id;
        Explosion_Create(&id, weapon->effect, part, palette, frame, dir, loc.x, loc.y, image);
    }
    IgiEvent_PlayPositionalSound(&p->weapon->sound, int(p->position.x)/24, int(p->position.y)/24, -1);
    initializeShot(p);
    p->previous = 0;
    p->next = g_projectileActiveHead;
    if (g_projectileActiveHead) g_projectileActiveHead->previous = p;
    g_projectileActiveHead = p;
    return 1;
}

// Compile the complete Weapon.c owner, including its previously matched routine.

struct SoundResource;
struct WeaponSoundSlot {
    int index, volume, state;
    SoundResource *resource;
};

// Field names shared with the retained Tfweapon.c parser where supported.
struct WeaponRecord {
    char name[64];
    int movement;
    float range;
    int field48, field4c, attribute50, firingInterval, attribute58;
    int directDamage, directDamageRadius;
    float speed, speed68, speed6c;
    int speed70;
    unsigned char field74;
    int energyWeapon;
    AnimType *animation;
    int smokeExplosionInterval;
    ExplosionType *smokeExplosion, *hitExplosion, *fireExplosion;
    int offense, damage, field98;
    unsigned char smartCollateral, canShootFlyers, canShootGround, canShootGroundUnits;
    unsigned char canShootBuildings, canShootIndirect, canOnlyShootHumans, canOnlyShootNonHumans;
    unsigned char canCancelBoosting, unknownA5[3], fieldA8;
    int fieldAC, fieldB0, fieldB4, fieldB8, fieldBC, fieldC0, fieldC4, fieldC8;
    unsigned char fieldCC, fieldCD, unknownCE[2], hasSelfDestruct;
    int fieldD4, fieldD8, fieldDC, fieldE0;
    WeaponSoundSlot fireSound, hitSound;
};

DR_I386_SIZE_CHECK(CheckWeaponRecordSize, sizeof(WeaponRecord) == 0x104);

extern "C" {
char weaponCondition202[] = "wtype";
char weaponFile202[] = "D:\\Dev\\Projects\\DarkReign\\Weapon.c";
char weaponDefaultName[] = "DEFAULT WEAPON";
void Sound_ResetState(WeaponSoundSlot *);
}

extern "C" void weapon_reset_504f0(WeaponRecord *w) {
    CHECK(202, w);
    memset(w, 0, sizeof(*w));
    memcpy(w->name, weaponDefaultName, sizeof(weaponDefaultName));
    w->movement = -1;
    w->range = -1.0f;
    w->field48 = -1;
    w->field4c = 0;
    w->attribute50 = -1;
    w->firingInterval = -1;
    w->attribute58 = -1;
    w->directDamage = 0;
    w->directDamageRadius = 0;
    w->speed = -1.0f;
    w->speed68 = -1.0f;
    w->speed6c = -1.0f;
    w->speed70 = -1;
    w->field74 = 0;
    w->energyWeapon = 0;
    w->animation = 0;
    w->smokeExplosionInterval = -1;
    w->smokeExplosion = 0;
    w->hitExplosion = 0;
    w->fireExplosion = 0;
    w->offense = -1;
    w->damage = 50;
    w->field98 = 5;
    w->smartCollateral = 0;
    w->canShootFlyers = 0;
    w->canShootGround = 0;
    w->canShootGroundUnits = 0;
    w->canShootBuildings = 0;
    w->canShootIndirect = 0;
    w->canOnlyShootHumans = 0;
    w->canOnlyShootNonHumans = 0;
    w->canCancelBoosting = 0;
    w->fieldA8 = 0;
    w->fieldAC = 0;
    w->fieldB0 = 1;
    w->fieldB4 = -1;
    w->fieldB8 = 50;
    w->fieldBC = 5;
    w->fieldC0 = 0;
    w->fieldC4 = 0;
    w->fieldC8 = 0;
    w->fieldCD = 0;
    w->fieldCC = 0;
    w->hasSelfDestruct = 0;
    w->fieldD4 = 0;
    w->fieldD8 = 100;
    w->fieldDC = 100;
    w->fieldE0 = 100;
    Sound_ResetState(&w->fireSound);
    Sound_ResetState(&w->hitSound);
}

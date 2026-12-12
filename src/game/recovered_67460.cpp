// LP64 override for src/recovered_67460.cpp (PartType_Validate).
// Fixes struct ValidationPartType tail-padding shift on LP64: embedding PartType
// (size 112 with 4B tail padding) shifted unknown54/halfRotationAngle/scanDelay
// by +4 bytes so scanDelay read the low 32 bits of UnitPartType::healthExplosions.
// Using flat fields matches UnitPartType (src/tfunit_93f10.cpp) byte-for-byte.

#include "unit.h"
#include "unit_part.h"
#include "game_report.h"
#include "sortdisp.h"
#include "sprite.h"
#include "part_type.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

static inline int &slotFrame(WeaponSlot &slot) {
    return *reinterpret_cast<int *>(slot.unknown04 + 4);
}

struct ValidationPartType {
    char spriteFilename[16];     // +0
    Sprite *sprite;              // +16 (LP64: 8B)
    int moveAnimation;           // +24
    int standingAnimation;       // +28
    int defaultFireAnimation;    // +32
    // 4B alignment padding -> +40
    WeaponSlot weapons[4];       // +40 (4 * 16B = 64B -> +104)
    int weaponCount;             // +104
    int unknown54;               // +108 (rotationRate)
    int halfRotationAngle;       // +112 (rotationalArc)
    int scanDelay;               // +116 (scanDelay)
};

#define PART_FILE(line) extern "C" const char validationFile##line[] = "D:\\Dev\\Projects\\DarkReign\\Parts.c"
PART_FILE(93);
PART_FILE(97);
PART_FILE(103);
PART_FILE(109);
PART_FILE(117);
PART_FILE(123);
PART_FILE(130);
PART_FILE(136);
extern "C" const char validationCondition[] = "pt";
extern "C" const char missingFilename[] = "Sprite filename not defined";
extern "C" const char missingHandle[] = "Sprite handle is NULL";
extern "C" const char invalidCount[] = "Invalid number of weapons %d";
extern "C" const char missingWeapon[] = "Weapon type for weapon %d is NULL";
extern "C" const char invalidFrame[] = "Bad fire frame %d for weapon %d";
extern "C" const char invalidAngle[] = "Bad half rotation angle %d";
extern "C" const char invalidScan[] = "Bad scan delay %d";

#define REPORT_SITE(n) g_reportFile = validationFile##n; g_reportLine = n

extern "C" int __fastcall PartType_Validate(ValidationPartType *pt) {
    int count;
    WeaponSlot *slot;
    int i;
    if (!pt)
        Game_Assert(93, validationFile93, validationCondition);
    if (!pt->spriteFilename[0]) {
        REPORT_SITE(97);
        Game_Report(1, missingFilename);
        return 0;
    }
    if (!pt->sprite) {
        REPORT_SITE(103);
        Game_Report(1, missingHandle);
        return 0;
    }
    count = pt->weaponCount;
    if (count < 0 || count > 4) {
        REPORT_SITE(109);
        Game_Report(1, invalidCount, pt->weaponCount);
        return 0;
    }
    i = 0;
    if (count > 0) {
        slot = pt->weapons;
        for (; i < count; ++slot, ++i) {
            if (!slot->weapon) {
                REPORT_SITE(117);
                Game_Report(1, missingWeapon, i);
                return 0;
            }
            if (slotFrame(*slot) < 0) {
                REPORT_SITE(123);
                Game_Report(1, invalidFrame, slotFrame(pt->weapons[i]), i);
                return 0;
            }
        }
    }
    if (pt->halfRotationAngle < 0) {
        REPORT_SITE(130);
        Game_Report(1, invalidAngle, pt->halfRotationAngle);
        return 0;
    }
    if (pt->scanDelay < 0) {
        REPORT_SITE(136);
        Game_Report(1, invalidScan, pt->scanDelay);
        return 0;
    }
    return 1;
}

// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x50020..0x50326 (774 bytes).
// Clean-room candidate reconstruction of Weapon.c projectile dump routine (lines 76..95).
// Note: evidence.md listed profile watcom-o2-fast, which does not exist in config/profiles.json;
// Weapon.c and its neighbors (0x504f0, 0x50670, 0x50810, 0x50960) use vc42-squad (VC4.2 /Gr /G5 /O2 /Oy-).

#include "game_report.h"
#include "unit_id.h"
#include "projectile_layout.h"

extern "C" {
// Retail Weapon.c source path copies (undecorated retail_source_path_001d9... exist in config/bindings.json;
// decorated _retail_source_path_001d9... aliases are recorded in missing_bindings for parent review).
extern const char retail_source_path_001d9634[];
extern const char retail_source_path_001d9668[];
extern const char retail_source_path_001d9698[];
extern const char retail_source_path_001d96c8[];
extern const char retail_source_path_001d96f8[];
extern const char retail_source_path_001d9728[];
extern const char retail_source_path_001d9764[];
extern const char retail_source_path_001d97a4[];
extern const char retail_source_path_001d97e4[];
extern const char retail_source_path_001d982c[];
extern const char retail_source_path_001d9878[];
extern const char retail_source_path_001d98ac[];
extern const char retail_source_path_001d98e4[];
extern const char retail_source_path_001d9918[];
extern const char retail_source_path_001d994c[];
extern const char retail_source_path_001d9998[];
extern const char retail_source_path_001d99d8[];

// Unbound retail .data format strings (recorded in missing_bindings):
extern const char text_1d9658[]; // "Projectile %08x"
extern const char text_1d968c[]; // " id = %d"
extern const char text_1d96bc[]; // " wtype = %s"
extern const char text_1d96ec[]; // " owner = %d"
extern const char text_1d971c[]; // " team = %d"
extern const char text_1d974c[]; // " distremaining = %.3f"
extern const char text_1d9788[]; // " xpos, ypos = (%.3f, %.3f)"
extern const char text_1d97c8[]; // " xvel, yvel = (%.3f, %.3f)"
extern const char text_1d9808[]; // " xunitvel, yunitvel = (%.3f, %.3f)"
extern const char text_1d9850[]; // " xtargetpos, ytargetpos = (%.3f, %.3f)"
extern const char text_1d989c[]; // " speed = %.3f"
extern const char text_1d98d0[]; // " orientation = %d"
extern const char text_1d9908[]; // " display = %08x"
extern const char text_1d993c[]; // " done animating"
extern const char text_1d9970[]; // " animiterator sprite,frame = %08x,%d"
extern const char text_1d99bc[]; // " smoketimeremaining = %d"
extern const char text_1d99fc[]; // " prev, next = %08x, %08x"
}

extern "C" void __fastcall provisional_sub_50020(Projectile *p) {
    UnitId_IsValid(&p->owner);
    Target_IsValid(&p->target);

    g_reportFile = retail_source_path_001d9634;
    g_reportLine = 76;
    Game_Report(0x40, text_1d9658, p);

    g_reportFile = retail_source_path_001d9668;
    g_reportLine = 77;
    Game_Report(0x40, text_1d968c, p->id);

    g_reportFile = retail_source_path_001d9698;
    g_reportLine = 78;
    Game_Report(0x40, text_1d96bc, p->weapon);

    g_reportFile = retail_source_path_001d96c8;
    g_reportLine = 79;
    Game_Report(0x40, text_1d96ec, p->owner.id);

    g_reportFile = retail_source_path_001d96f8;
    g_reportLine = 80;
    Game_Report(0x40, text_1d971c, p->team);

    g_reportFile = retail_source_path_001d9728;
    g_reportLine = 81;
    Game_Report(0x40, text_1d974c, p->remaining);

    g_reportFile = retail_source_path_001d9764;
    g_reportLine = 82;
    Game_Report(0x40, text_1d9788, p->position.x, p->position.y);

    g_reportFile = retail_source_path_001d97a4;
    g_reportLine = 83;
    Game_Report(0x40, text_1d97c8, p->velocity.x, p->velocity.y);

    g_reportFile = retail_source_path_001d97e4;
    g_reportLine = 84;
    Game_Report(0x40, text_1d9808, p->normal.x, p->normal.y);

    g_reportFile = retail_source_path_001d982c;
    g_reportLine = 85;
    Game_Report(0x40, text_1d9850, p->destination.x, p->destination.y);

    g_reportFile = retail_source_path_001d9878;
    g_reportLine = 86;
    Game_Report(0x40, text_1d989c, p->speed);

    g_reportFile = retail_source_path_001d98ac;
    g_reportLine = 87;
    Game_Report(0x40, text_1d98d0, p->direction);

    g_reportFile = retail_source_path_001d98e4;
    g_reportLine = 88;
    Game_Report(0x40, text_1d9908, p->display);

    if (p->animation.finished) {
        g_reportFile = retail_source_path_001d9918;
        g_reportLine = 90;
        Game_Report(0x40, text_1d993c);
    } else {
        g_reportFile = retail_source_path_001d994c;
        g_reportLine = 92;
        Game_Report(0x40, text_1d9970, p->animation.sprite, p->animation.spriteFrame);
    }

    g_reportFile = retail_source_path_001d9998;
    g_reportLine = 93;
    Game_Report(0x40, text_1d99bc, p->field78);

    g_reportFile = retail_source_path_001d99d8;
    g_reportLine = 95;
    Game_Report(0x40, text_1d99fc, p->previous, p->next);
}

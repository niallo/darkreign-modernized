// LP64 override for src/recovery_98060.cpp (HealthExplosion_Insert).
// Preserves 64-bit ExplosionType* effect pointer without int truncation,
// matching HealthExplosion in src/health_explosions_first_crossed.cpp.
#include <stddef.h>

#include "game_error.h"
#include "retail_strings.h"

struct ExplosionType;

struct HealthExplosionNode {
    int threshold;
    unsigned flags;
    ExplosionType *effect;
    HealthExplosionNode *next;
};

extern "C" {
extern char retail_source_path_001f2418[];
extern char g_healthExplAllocTag[];

void *__fastcall Game_Allocate(unsigned size);

int __fastcall HealthExplosion_Insert(
    HealthExplosionNode **head,
    int threshold,
    unsigned flags,
    ExplosionType *effect) {
    HealthExplosionNode **link = head;
    HealthExplosionNode *cur = *head;

    HealthExplosionNode *node = (HealthExplosionNode *)Game_Allocate(sizeof(HealthExplosionNode));
    if (!node) {
        g_errorFile = DR_STR(retail_source_path_001f2418, "D:\\Dev\\Projects\\DarkReign\\Hlthexpl.c");
        g_errorLine = 56;
        Game_Error(3, DR_STR(g_healthExplAllocTag, "healthexpl"));
    }

    node->threshold = threshold;
    node->flags = flags;
    node->effect = effect;

    while (cur != NULL && cur->threshold > node->threshold) {
        link = &cur->next;
        cur = cur->next;
    }

    node->next = cur;
    *link = node;
    return 1;
}
}

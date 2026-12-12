struct ExplosionType;

struct HealthExplosion {
    int threshold;
    unsigned flags;
    ExplosionType *effect;
    HealthExplosion *next;
};

extern "C" void __fastcall Game_FreeSlot(void *slot);

extern "C" void __fastcall HealthExplosions_Clear(HealthExplosion **head) {
    HealthExplosion *node = *head;
    while (node) {
        HealthExplosion *next = node->next;
        Game_FreeSlot(&node);
        node = next;
    }
    *head = 0;
}
extern "C" HealthExplosion *__fastcall HealthExplosions_NextCrossed(int previous, int current, HealthExplosion *node) {
    if (node) {
        node = node->next;
        if (node && node->threshold < previous && node->threshold >= current)
            return node;
    }
    return 0;
}

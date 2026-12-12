// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x98000, 0x98022) (34 bytes).
// Queue provenance: @HealthExplosions_FirstCrossed@12 (reused from config/bindings.json).
// Sibling of HealthExplosions_NextCrossed (0x98030) in src/health_explosions.cpp.
// Walks a linked list of HealthExplosion nodes from head and returns the first
// node whose threshold satisfies current <= threshold < previous, or NULL.

struct ExplosionType;

struct HealthExplosion {
    int threshold;
    unsigned flags;
    ExplosionType *effect;
    HealthExplosion *next;
};

extern "C" HealthExplosion *__fastcall HealthExplosions_FirstCrossed(
    int previous,
    int current,
    HealthExplosion *node) {
    while (node) {
        int threshold = node->threshold;
        if (threshold < previous && current <= threshold) {
            break;
        }
        node = node->next;
    }
    return node;
}

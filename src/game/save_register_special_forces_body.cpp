#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x80df0, 0x80e1c) (44 bytes).
// Existing binding at 0x80df0: @Save_RegisterSpecialForcesBody@4.
// Registers the three ListCell pointer slots (cachedCell, head, tail) of an
// AiSpecialForces unit LinkList for save-game serialization under tag 0x6e.

#include "linklist.h"

struct AiSpecialForces {
    int id;
    LinkList units;
    int teamId;
    int areaWidth;
    int areaHeight;
    int areaX;
    int areaY;
};

DR_I386_SIZE_CHECK(AiSpecialForcesSizeCheck, sizeof(AiSpecialForces) == 0x2c);

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250

void __fastcall Save_RegisterSpecialForcesBody(AiSpecialForces *specialForces) {
    Save_RegisterPointer(&specialForces->units.cachedCell, specialForces->units.cachedCell, 0x6e);
    Save_RegisterPointer(&specialForces->units.head, specialForces->units.head, 0x6e);
    Save_RegisterPointer(&specialForces->units.tail, specialForces->units.tail, 0x6e);
}
}

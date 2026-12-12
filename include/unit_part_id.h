#pragma once

#include "unit_part.h"

struct UnitPartId {
    UnitPart *part;
    int id;
};

static inline int unitPartIdMatches(const UnitPartId *ref) {
    return ref->part && ref->id == ref->part->id;
}

#pragma once

struct SquadMember;

typedef struct UnitId {
    struct SquadMember *unit;
    int id;
} UnitId;

#ifdef __cplusplus
extern "C" {
#endif
void __fastcall UnitId_Clear(UnitId *uid);
#ifdef __cplusplus
}
#endif

#pragma once

struct SquadMember;
struct SquadOwner;

extern "C" {
int __fastcall SquadMember_Weight(SquadMember *unit, SquadOwner *team);
}

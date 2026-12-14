#pragma once
struct SquadMember;
namespace strategic {
bool active();
void draw();
SquadMember *pick(int x, int y);
}

#pragma once

struct SquadMember;

// Direct single-player orders get one accelerated path. Keep provenance out of
// the retail unit layout and match deferred moves by their nonzero request ID.
namespace PlayerPath {
void forceClassic();
bool locked();
bool enhanced();
void setEnhanced(bool value);
void markMove(SquadMember *unit, unsigned request);
void setAttack(SquadMember *unit, bool direct);
bool takeAttack(SquadMember *unit);
void markApproach(SquadMember *unit, unsigned request);
bool enqueue(SquadMember *unit);
bool busy();
bool contains(SquadMember *unit);
void cancel(SquadMember *unit);
void release(SquadMember *unit);
void reset();
}

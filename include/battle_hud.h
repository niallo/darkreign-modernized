#pragma once
struct PendingEvent;
namespace hud {
void reset();
void draw();
bool event(const PendingEvent &);
bool doubleTap(int slot);
bool doubleClick(int id);
void selectMilitary();
}

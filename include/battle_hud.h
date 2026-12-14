#pragma once
struct PendingEvent;
namespace hud {
void reset();
void draw();
void drawOrders();
void confirm(int x, int y, bool attack);
bool event(const PendingEvent &);
bool doubleTap(int slot);
bool doubleClick(int id);
void selectMilitary();
void economyKey(int code);
void recordIncome(int team, int credits);
}

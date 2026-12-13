#pragma once
struct PendingEvent;
int dr_display_shell();
bool dr_display_event(const PendingEvent &event);
void dr_display_draw();
bool dr_display_menu_active();

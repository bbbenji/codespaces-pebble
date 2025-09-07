#pragma once

#include <pebble.h>

// UI component creation and management
void ui_init(Window *window);
void ui_deinit(void);
void ui_update_time(void);
void ui_reload_fonts(void);

// Individual component updates
void ui_update_date(struct tm *tick_time);
void ui_update_time_display(struct tm *tick_time);
void ui_update_battery(void);
void ui_update_widgets(void);
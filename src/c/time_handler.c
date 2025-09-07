#include "time_handler.h"
#include "ui.h"

// Tick handler for time updates
static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  ui_update_time();
}

// Initialize time service
void time_handler_init(void) {
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
}

// Clean up time service
void time_handler_deinit(void) {
  tick_timer_service_unsubscribe();
}
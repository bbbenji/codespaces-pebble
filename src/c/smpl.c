#include <pebble.h>
#include "ui.h"
#include "time_handler.h"
#include "config.h"
#include "messaging.h"

static Window *s_main_window;

// Window event handlers
static void main_window_load(Window *window) {
  ui_init(window);
}

static void main_window_unload(Window *window) {
  ui_deinit();
}

// Application initialization
static void init() {
  // Create main window
  s_main_window = window_create();
  if (!s_main_window) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to create main window");
    return;
  }
  
  // Set window handlers
  window_set_window_handlers(s_main_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload
  });
  
  // Initialize configuration and messaging
  config_init();
  messaging_init();
  
  // Initialize time service
  time_handler_init();
  
  // Push window to stack and trigger initial display update
  window_stack_push(s_main_window, true);
  ui_update_time();
}

// Application cleanup
static void deinit() {
  messaging_deinit();
  config_deinit();
  time_handler_deinit();
  
  if (s_main_window) {
    window_destroy(s_main_window);
    s_main_window = NULL;
  }
}

int main(void) {
  init();
  app_event_loop();
  deinit();
  return 0;
}
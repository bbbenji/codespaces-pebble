#include <pebble.h>

static Window *s_main_window;
static TextLayer *s_hours_layer;
static TextLayer *s_minutes_layer;
static char s_hours_buffer[4];
static char s_minutes_buffer[4];

static void main_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_hours_layer = text_layer_create(
      GRect(0, PBL_IF_ROUND_ELSE(30, 25), bounds.size.w, 60));

  if (s_hours_layer) {
    text_layer_set_background_color(s_hours_layer, GColorClear);
    text_layer_set_text_color(s_hours_layer, GColorBlack);
    text_layer_set_text(s_hours_layer, "--");
    text_layer_set_font(s_hours_layer, fonts_get_system_font(FONT_KEY_BITHAM_42_BOLD));
    text_layer_set_text_alignment(s_hours_layer, GTextAlignmentCenter);
    layer_add_child(window_layer, text_layer_get_layer(s_hours_layer));
  }

  s_minutes_layer = text_layer_create(
      GRect(0, PBL_IF_ROUND_ELSE(85, 80), bounds.size.w, 60));

  if (s_minutes_layer) {
    text_layer_set_background_color(s_minutes_layer, GColorClear);
    text_layer_set_text_color(s_minutes_layer, GColorBlack);
    text_layer_set_text(s_minutes_layer, "--");
    text_layer_set_font(s_minutes_layer, fonts_get_system_font(FONT_KEY_BITHAM_42_BOLD));
    text_layer_set_text_alignment(s_minutes_layer, GTextAlignmentCenter);
    layer_add_child(window_layer, text_layer_get_layer(s_minutes_layer));
  }
}

static void update_time() {
  if (!s_hours_layer || !s_minutes_layer) return;

  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);

  if (tick_time) {
    strftime(s_hours_buffer, sizeof(s_hours_buffer), 
             clock_is_24h_style() ? "%H" : "%I", tick_time);
    strftime(s_minutes_buffer, sizeof(s_minutes_buffer), "%M", tick_time);
    
    text_layer_set_text(s_hours_layer, s_hours_buffer);
    text_layer_set_text(s_minutes_layer, s_minutes_buffer);
  }
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  update_time();
}

static void main_window_unload(Window *window) {
  if (s_hours_layer) {
    text_layer_destroy(s_hours_layer);
    s_hours_layer = NULL;
  }
  if (s_minutes_layer) {
    text_layer_destroy(s_minutes_layer);
    s_minutes_layer = NULL;
  }
}

static void init() {
  s_main_window = window_create();
  if (!s_main_window) return;

  window_set_window_handlers(s_main_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload
  });

  window_stack_push(s_main_window, true);
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  update_time();
}

static void deinit() {
  tick_timer_service_unsubscribe();
  
  if (s_main_window) {
    window_destroy(s_main_window);
    s_main_window = NULL;
  }
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
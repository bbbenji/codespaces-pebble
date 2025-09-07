#include <pebble.h>

static Window *s_main_window;
static TextLayer *s_date_layer, *s_hours_layer, *s_minutes_layer, *s_battery_layer;
static Layer *s_battery_icon_layer;
static char s_date_buffer[8], s_hours_buffer[4], s_minutes_buffer[4], s_battery_buffer[8];

// Battery icon drawing
static void battery_icon_update_proc(Layer *layer, GContext *ctx) {
  int battery_level = battery_state_service_peek().charge_percent;
  
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_context_set_stroke_color(ctx, GColorBlack);
  
  // Battery outline and tip
  graphics_draw_rect(ctx, GRect(3, 4, 7, 11));
  graphics_fill_rect(ctx, GRect(5, 2, 3, 2), 0, GCornerNone);
  
  // Fill level
  if (battery_level > 0) {
    int fill_height = (battery_level * 9) / 100;
    graphics_fill_rect(ctx, GRect(4, 14 - fill_height, 5, fill_height), 0, GCornerNone);
  }
}

// Create text layer
static TextLayer* create_text_layer(GRect frame, GFont font, GTextAlignment alignment) {
  TextLayer *layer = text_layer_create(frame);
  if (layer) {
    text_layer_set_background_color(layer, GColorClear);
    text_layer_set_text_color(layer, GColorBlack);
    text_layer_set_font(layer, font);
    text_layer_set_text_alignment(layer, alignment);
  }
  return layer;
}

// Update display
static void update_time() {
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);
  if (!tick_time) return;
  
  // Format date and uppercase
  strftime(s_date_buffer, sizeof(s_date_buffer), "%a %d", tick_time);
  for (int i = 0; i < 3; i++) {
    if (s_date_buffer[i] >= 'a') s_date_buffer[i] -= 32;
  }
  
  // Format time
  strftime(s_hours_buffer, sizeof(s_hours_buffer), clock_is_24h_style() ? "%H" : "%I", tick_time);
  strftime(s_minutes_buffer, sizeof(s_minutes_buffer), "%M", tick_time);
  snprintf(s_battery_buffer, sizeof(s_battery_buffer), "%d%%", battery_state_service_peek().charge_percent);
  
  // Update display
  text_layer_set_text(s_date_layer, s_date_buffer);
  text_layer_set_text(s_hours_layer, s_hours_buffer);
  text_layer_set_text(s_minutes_layer, s_minutes_buffer);
  text_layer_set_text(s_battery_layer, s_battery_buffer);
  layer_mark_dirty(s_battery_icon_layer);
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  update_time();
}

// UI setup
static void main_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);
  int center_y = bounds.size.h / 2;
  int half_width = bounds.size.w / 2;
  
  // Load fonts
  GFont font_16 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_REGULAR_16));
  GFont font_48_light = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_LIGHT_48));
  GFont font_48 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_REGULAR_48));
  
  // Create layers
  s_date_layer = create_text_layer(GRect(0, center_y - 64, bounds.size.w, 24), font_16, GTextAlignmentCenter);
  s_hours_layer = create_text_layer(GRect(0, center_y - 53, bounds.size.w, 48), font_48_light, GTextAlignmentCenter);
  s_minutes_layer = create_text_layer(GRect(0, center_y - 8, bounds.size.w, 48), font_48, GTextAlignmentCenter);
  s_battery_layer = create_text_layer(GRect(half_width - 10, center_y + 42, 40, 24), font_16, GTextAlignmentLeft);
  
  s_battery_icon_layer = layer_create(GRect(half_width - 25, center_y + 43, 12, 24));
  layer_set_update_proc(s_battery_icon_layer, battery_icon_update_proc);
  
  // Add to window
  layer_add_child(window_layer, text_layer_get_layer(s_date_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_hours_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_minutes_layer));
  layer_add_child(window_layer, text_layer_get_layer(s_battery_layer));
  layer_add_child(window_layer, s_battery_icon_layer);
}

// Cleanup
static void main_window_unload(Window *window) {
  text_layer_destroy(s_date_layer);
  text_layer_destroy(s_hours_layer);
  text_layer_destroy(s_minutes_layer);
  text_layer_destroy(s_battery_layer);
  layer_destroy(s_battery_icon_layer);
}

static void init() {
  s_main_window = window_create();
  window_set_window_handlers(s_main_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload
  });
  
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  window_stack_push(s_main_window, true);
  update_time();
}

static void deinit() {
  tick_timer_service_unsubscribe();
  window_destroy(s_main_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
  return 0;
}
#include <pebble.h>

// Global UI components
static Window *s_main_window;
static TextLayer *s_date_layer;
static TextLayer *s_hours_layer;
static TextLayer *s_minutes_layer;
static TextLayer *s_battery_layer;
static Layer *s_battery_icon_layer;

// Time display buffers
static char s_date_buffer[8];    // "SUN 07" + null terminator + padding
static char s_hours_buffer[4];   // "00" + null terminator + padding
static char s_minutes_buffer[4]; // "00" + null terminator + padding
static char s_battery_buffer[8]; // "100%" + null terminator + padding

// Battery icon drawing function
static void battery_icon_update_proc(Layer *layer, GContext *ctx) {
  // Get battery state
  BatteryChargeState battery_state = battery_state_service_peek();
  int battery_level = battery_state.charge_percent;
  
  // Battery dimensions
  const int outline_x = 3, outline_y = 4;
  const int outline_w = 6, outline_h = 11;
  const int tip_x = 5, tip_y = 2;
  const int tip_w = 2, tip_h = 2;
  const int inner_margin = 1;
  const int inner_h = outline_h - (2 * inner_margin);
  
  // Draw battery outline
  GRect battery_outline = GRect(outline_x, outline_y, outline_w, outline_h);
  graphics_context_set_stroke_color(ctx, GColorBlack);
  graphics_context_set_stroke_width(ctx, 1);
  graphics_draw_rect(ctx, battery_outline);
  
  // Draw battery tip (positive terminal)
  GRect battery_tip = GRect(tip_x, tip_y, tip_w, tip_h);
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, battery_tip, 0, GCornerNone);
  
  // Draw battery fill level based on percentage
  if (battery_level > 0) {
    int fill_height = (battery_level * inner_h) / 100;
    int fill_y = outline_y + outline_h - inner_margin - fill_height;
    GRect battery_fill = GRect(outline_x + inner_margin, fill_y, 
                              outline_w - (2 * inner_margin), fill_height);
    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, battery_fill, 0, GCornerNone);
  }
}

// Helper function to create and configure a text layer
static TextLayer* create_time_layer(GRect frame, GFont font) {
  TextLayer *layer = text_layer_create(frame);
  if (!layer) return NULL;
  
  text_layer_set_background_color(layer, GColorClear);
  text_layer_set_text_color(layer, GColorBlack);
  text_layer_set_text(layer, "--");
  text_layer_set_font(layer, font);
  text_layer_set_text_alignment(layer, GTextAlignmentCenter);
  
  return layer;
}

// Initialize UI when main window loads
static void main_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);
  
  // Calculate center line and positioning
  int center_y = bounds.size.h / 2;
  
  // Create date display - above hours
  // LECO Regular 16px font
  GRect date_frame = GRect(0, center_y - 48 - 16, bounds.size.w, 24);
  s_date_layer = create_time_layer(date_frame, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_REGULAR_16)));
  if (s_date_layer) {
    layer_add_child(window_layer, text_layer_get_layer(s_date_layer));
  }
  
  // Create hours display - above center line
  // LECO Light 48px font
  GRect hours_frame = GRect(0, center_y - 48 - 5, bounds.size.w, 48);
  s_hours_layer = create_time_layer(hours_frame, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_LIGHT_48)));
  if (s_hours_layer) {
    layer_add_child(window_layer, text_layer_get_layer(s_hours_layer));
  }
  
  // Create minutes display - below center line
  // LECO Regular 48px font
  GRect minutes_frame = GRect(0, center_y - 8, bounds.size.w, 48);
  s_minutes_layer = create_time_layer(minutes_frame, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_REGULAR_48)));
  if (s_minutes_layer) {
    layer_add_child(window_layer, text_layer_get_layer(s_minutes_layer));
  }
  
  // Create battery display - centered as a group (icon + text)
  int battery_y = center_y + 1 + 48 + 4 - 10;
  
  // Battery icon - positioned closer to text for better grouping
  GRect battery_icon_frame = GRect(bounds.size.w / 2 - 25, battery_y, 12, 24);
  s_battery_icon_layer = layer_create(battery_icon_frame);
  layer_set_update_proc(s_battery_icon_layer, battery_icon_update_proc);
  if (s_battery_icon_layer) {
    layer_add_child(window_layer, s_battery_icon_layer);
  }
  
  // Battery percentage text - positioned right next to icon
  // LECO Regular 16px font (same as date)
  GRect battery_frame = GRect(bounds.size.w / 2 - 10, battery_y - 1, 40, 24);
  s_battery_layer = create_time_layer(battery_frame, fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_REGULAR_16)));
  if (s_battery_layer) {
    text_layer_set_text_alignment(s_battery_layer, GTextAlignmentLeft);
    layer_add_child(window_layer, text_layer_get_layer(s_battery_layer));
  }
}

// Update time display with current time
static void update_time() {
  // Safety check - ensure layers exist
  if (!s_date_layer || !s_hours_layer || !s_minutes_layer || !s_battery_layer || !s_battery_icon_layer) return;
  
  // Get current time
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);
  
  if (tick_time) {
    // Format date as "SUN 07"
    strftime(s_date_buffer, sizeof(s_date_buffer), "%a %d", tick_time);
    
    // Convert day abbreviation to uppercase
    for (int i = 0; i < 3; i++) {
      if (s_date_buffer[i] >= 'a' && s_date_buffer[i] <= 'z') {
        s_date_buffer[i] = s_date_buffer[i] - 'a' + 'A';
      }
    }
    
    // Format hours based on 12/24 hour preference
    const char *hour_format = clock_is_24h_style() ? "%H" : "%I";
    strftime(s_hours_buffer, sizeof(s_hours_buffer), hour_format, tick_time);
    strftime(s_minutes_buffer, sizeof(s_minutes_buffer), "%M", tick_time);
    
    // Get battery percentage
    BatteryChargeState battery_state = battery_state_service_peek();
    snprintf(s_battery_buffer, sizeof(s_battery_buffer), "%d%%", battery_state.charge_percent);
    
    // Update display
    text_layer_set_text(s_date_layer, s_date_buffer);
    text_layer_set_text(s_hours_layer, s_hours_buffer);
    text_layer_set_text(s_minutes_layer, s_minutes_buffer);
    text_layer_set_text(s_battery_layer, s_battery_buffer);
    
    // Refresh battery icon
    layer_mark_dirty(s_battery_icon_layer);
  }
}

// Called every minute by the tick timer service
static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  update_time();
}

// Clean up UI when main window unloads
static void main_window_unload(Window *window) {
  // Destroy text layers and reset pointers
  if (s_date_layer) {
    text_layer_destroy(s_date_layer);
    s_date_layer = NULL;
  }
  if (s_hours_layer) {
    text_layer_destroy(s_hours_layer);
    s_hours_layer = NULL;
  }
  if (s_minutes_layer) {
    text_layer_destroy(s_minutes_layer);
    s_minutes_layer = NULL;
  }
  if (s_battery_layer) {
    text_layer_destroy(s_battery_layer);
    s_battery_layer = NULL;
  }
  if (s_battery_icon_layer) {
    layer_destroy(s_battery_icon_layer);
    s_battery_icon_layer = NULL;
  }
}

// Initialize the watchface application
static void init() {
  // Create main window
  s_main_window = window_create();
  if (!s_main_window) return;
  
  // Set up window event handlers
  window_set_window_handlers(s_main_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload
  });
  
  // Display window and start time updates
  window_stack_push(s_main_window, true);
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  update_time(); // Show time immediately
}

// Clean up resources when app closes
static void deinit() {
  // Unsubscribe from timer service
  tick_timer_service_unsubscribe();
  
  // Destroy main window
  if (s_main_window) {
    window_destroy(s_main_window);
    s_main_window = NULL;
  }
}

// Application entry point
int main(void) {
  init();
  app_event_loop();
  deinit();
  return 0; // Good practice to return a value
}
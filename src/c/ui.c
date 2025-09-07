#include "ui.h"
#include "config.h"

static TextLayer *s_date_layer, *s_hours_layer, *s_minutes_layer, *s_battery_layer;
static Layer *s_battery_icon_layer;
static char s_date_buffer[8], s_hours_buffer[4], s_minutes_buffer[4], s_battery_buffer[8];
static GFont s_font_16, s_font_48_light, s_font_48_regular, s_font_48_bold;

// Battery icon drawing procedure
static void battery_icon_update_proc(Layer *layer, GContext *ctx) {
  BatteryChargeState battery_state = battery_state_service_peek();
  int battery_level = battery_state.charge_percent;
  
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_context_set_stroke_color(ctx, GColorBlack);
  
  // Draw battery outline and tip
  graphics_draw_rect(ctx, GRect(3, 4, 7, 11));
  graphics_fill_rect(ctx, GRect(5, 2, 3, 2), 0, GCornerNone);
  
  // Fill battery level indicator
  if (battery_level > 0) {
    int fill_height = (battery_level * 9) / 100;
    graphics_fill_rect(ctx, GRect(4, 14 - fill_height, 5, fill_height), 0, GCornerNone);
  }
}

// Helper function to create and configure text layers
static TextLayer* create_text_layer(GRect frame, GFont font, GTextAlignment alignment) {
  TextLayer *layer = text_layer_create(frame);
  if (!layer) {
    return NULL;
  }
  
  text_layer_set_background_color(layer, GColorClear);
  text_layer_set_text_color(layer, GColorBlack);
  text_layer_set_font(layer, font);
  text_layer_set_text_alignment(layer, alignment);
  
  return layer;
}

// Get font based on configuration
static GFont get_font_for_weight(FontWeight weight) {
  switch (weight) {
    case FONT_LIGHT:
      return s_font_48_light;
    case FONT_BOLD:
      return s_font_48_bold;
    case FONT_REGULAR:
    default:
      return s_font_48_regular;
  }
}

// Load custom fonts with error handling
static bool load_fonts(void) {
  s_font_16 = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_REGULAR_16));
  s_font_48_light = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_LIGHT_48));
  s_font_48_regular = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_REGULAR_48));
  s_font_48_bold = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_LECO_BOLD_48));
  
  return (s_font_16 && s_font_48_light && s_font_48_regular && s_font_48_bold);
}

// Update date display with proper formatting
void ui_update_date(struct tm *tick_time) {
  if (!tick_time || !s_date_layer) return;
  
  strftime(s_date_buffer, sizeof(s_date_buffer), "%a %d", tick_time);
  
  // Convert day abbreviation to uppercase
  for (int i = 0; i < 3 && s_date_buffer[i]; i++) {
    if (s_date_buffer[i] >= 'a' && s_date_buffer[i] <= 'z') {
      s_date_buffer[i] -= 32;
    }
  }
  
  text_layer_set_text(s_date_layer, s_date_buffer);
}

// Update time display with 12/24 hour format support
void ui_update_time_display(struct tm *tick_time) {
  if (!tick_time || !s_hours_layer || !s_minutes_layer) return;
  
  strftime(s_hours_buffer, sizeof(s_hours_buffer), 
           clock_is_24h_style() ? "%H" : "%I", tick_time);
  strftime(s_minutes_buffer, sizeof(s_minutes_buffer), "%M", tick_time);
  
  text_layer_set_text(s_hours_layer, s_hours_buffer);
  text_layer_set_text(s_minutes_layer, s_minutes_buffer);
}

// Update battery display
void ui_update_battery(void) {
  if (!s_battery_layer || !s_battery_icon_layer) return;
  
  BatteryChargeState battery_state = battery_state_service_peek();
  snprintf(s_battery_buffer, sizeof(s_battery_buffer), "%d%%", battery_state.charge_percent);
  
  text_layer_set_text(s_battery_layer, s_battery_buffer);
  layer_mark_dirty(s_battery_icon_layer);
}

// Update all UI elements
void ui_update_time(void) {
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);
  
  if (!tick_time) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to get local time");
    return;
  }
  
  ui_update_date(tick_time);
  ui_update_time_display(tick_time);
  ui_update_battery();
}

// Initialize UI components
void ui_init(Window *window) {
  if (!window) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "Window is null");
    return;
  }
  
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);
  int center_y = bounds.size.h / 2;
  int half_width = bounds.size.w / 2;
  
  // Load fonts
  if (!load_fonts()) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to load fonts");
    return;
  }
  
  // Create text layers
  s_date_layer = create_text_layer(
    GRect(0, center_y - 64, bounds.size.w, 24), 
    s_font_16, 
    GTextAlignmentCenter
  );
  
  Config *config = config_get();
  s_hours_layer = create_text_layer(
    GRect(0, center_y - 53, bounds.size.w, 48), 
    get_font_for_weight(config->hours_font), 
    GTextAlignmentCenter
  );
  
  s_minutes_layer = create_text_layer(
    GRect(0, center_y - 8, bounds.size.w, 48), 
    get_font_for_weight(config->minutes_font), 
    GTextAlignmentCenter
  );
  
  s_battery_layer = create_text_layer(
    GRect(half_width - 10, center_y + 42, 40, 24), 
    s_font_16, 
    GTextAlignmentLeft
  );
  
  // Create battery icon layer
  s_battery_icon_layer = layer_create(GRect(half_width - 25, center_y + 43, 12, 24));
  if (s_battery_icon_layer) {
    layer_set_update_proc(s_battery_icon_layer, battery_icon_update_proc);
  }
  
  // Add layers to window if they were created successfully
  if (s_date_layer) {
    layer_add_child(window_layer, text_layer_get_layer(s_date_layer));
  }
  if (s_hours_layer) {
    layer_add_child(window_layer, text_layer_get_layer(s_hours_layer));
  }
  if (s_minutes_layer) {
    layer_add_child(window_layer, text_layer_get_layer(s_minutes_layer));
  }
  if (s_battery_layer) {
    layer_add_child(window_layer, text_layer_get_layer(s_battery_layer));
  }
  if (s_battery_icon_layer) {
    layer_add_child(window_layer, s_battery_icon_layer);
  }
}

// Clean up UI components
void ui_deinit(void) {
  // Destroy text layers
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
  
  // Destroy custom layer
  if (s_battery_icon_layer) {
    layer_destroy(s_battery_icon_layer);
    s_battery_icon_layer = NULL;
  }
}

// Reload fonts when configuration changes
void ui_reload_fonts(void) {
  if (!s_hours_layer || !s_minutes_layer) return;
  
  Config *config = config_get();
  text_layer_set_font(s_hours_layer, get_font_for_weight(config->hours_font));
  text_layer_set_font(s_minutes_layer, get_font_for_weight(config->minutes_font));
}
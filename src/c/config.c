#include "config.h"

#define SETTINGS_KEY 1

static Config s_config;

Config* config_get(void) {
  return &s_config;
}

void config_set_hours_font(FontWeight font) {
  s_config.hours_font = font;
}

void config_set_minutes_font(FontWeight font) {
  s_config.minutes_font = font;
}

void config_save(void) {
  persist_write_data(SETTINGS_KEY, &s_config, sizeof(s_config));
}

void config_load(void) {
  if (persist_exists(SETTINGS_KEY)) {
    persist_read_data(SETTINGS_KEY, &s_config, sizeof(s_config));
  } else {
    // Set defaults: Light for hours, Regular for minutes
    s_config.hours_font = FONT_LIGHT;
    s_config.minutes_font = FONT_REGULAR;
    config_save();
  }
}

void config_init(void) {
  config_load();
}

void config_deinit(void) {
  // Nothing to clean up
}
#pragma once

#include <pebble.h>

typedef enum {
  FONT_LIGHT = 0,
  FONT_REGULAR = 1, 
  FONT_BOLD = 2
} FontWeight;

typedef struct {
  FontWeight hours_font;
  FontWeight minutes_font;
} Config;

void config_init(void);
void config_deinit(void);
Config* config_get(void);
void config_save(void);
void config_load(void);
void config_set_hours_font(FontWeight font);
void config_set_minutes_font(FontWeight font);
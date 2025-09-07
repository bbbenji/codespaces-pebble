#pragma once

#include <pebble.h>

typedef enum {
  FONT_LIGHT = 0,
  FONT_REGULAR = 1, 
  FONT_BOLD = 2
} FontWeight;

typedef enum {
  WIDGET_NONE = 0,
  WIDGET_TEMPERATURE = 1,
  WIDGET_DATE = 2,
  WIDGET_BATTERY = 3
} WidgetType;

typedef struct {
  FontWeight hours_font;
  FontWeight minutes_font;
  WidgetType left_widget;
  WidgetType right_widget;
  int temperature;
} Config;

void config_init(void);
void config_deinit(void);
Config* config_get(void);
void config_save(void);
void config_load(void);
void config_set_hours_font(FontWeight font);
void config_set_minutes_font(FontWeight font);
void config_set_left_widget(WidgetType widget);
void config_set_right_widget(WidgetType widget);
void config_set_temperature(int temperature);
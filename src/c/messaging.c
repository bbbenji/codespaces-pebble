#include "messaging.h"
#include "config.h"
#include "ui.h"

static void inbox_received_callback(DictionaryIterator *iterator, void *context) {
  // Look for configuration changes
  Tuple *hours_font_tuple = dict_find(iterator, MESSAGE_KEY_HoursFont);
  Tuple *minutes_font_tuple = dict_find(iterator, MESSAGE_KEY_MinutesFont);
  Tuple *left_widget_tuple = dict_find(iterator, MESSAGE_KEY_LeftWidget);
  Tuple *right_widget_tuple = dict_find(iterator, MESSAGE_KEY_RightWidget);
  Tuple *temperature_tuple = dict_find(iterator, MESSAGE_KEY_Temperature);
  
  bool config_changed = false;
  
  if (hours_font_tuple) {
    FontWeight font = (FontWeight)hours_font_tuple->value->int32;
    config_set_hours_font(font);
    config_changed = true;
  }
  
  if (minutes_font_tuple) {
    FontWeight font = (FontWeight)minutes_font_tuple->value->int32;
    config_set_minutes_font(font);
    config_changed = true;
  }
  
  if (left_widget_tuple) {
    WidgetType widget = (WidgetType)left_widget_tuple->value->int32;
    config_set_left_widget(widget);
    config_changed = true;
  }
  
  if (right_widget_tuple) {
    WidgetType widget = (WidgetType)right_widget_tuple->value->int32;
    config_set_right_widget(widget);
    config_changed = true;
  }
  
  if (temperature_tuple) {
    int temperature = temperature_tuple->value->int32;
    config_set_temperature(temperature);
    config_changed = true;
  }
  
  if (config_changed) {
    config_save();
    ui_reload_fonts();
    ui_update_time();
  }
}

static void inbox_dropped_callback(AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Message dropped: %d", reason);
}

static void outbox_failed_callback(DictionaryIterator *iterator, AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Outbox send failed: %d", reason);
}

static void outbox_sent_callback(DictionaryIterator *iterator, void *context) {
  APP_LOG(APP_LOG_LEVEL_INFO, "Outbox send success");
}

void messaging_init(void) {
  // Register callbacks
  app_message_register_inbox_received(inbox_received_callback);
  app_message_register_inbox_dropped(inbox_dropped_callback);
  app_message_register_outbox_failed(outbox_failed_callback);
  app_message_register_outbox_sent(outbox_sent_callback);
  
  // Open AppMessage with appropriate buffer sizes
  app_message_open(64, 64);
}

void messaging_deinit(void) {
  // AppMessage is automatically deinitialized
}
#include "comm.h"

void inbox_received_handler(DictionaryIterator *iter, void *context) {
  AppState *app_state = data_get_app_state();

  // Progress
  if (packet_contains_key(iter, MESSAGE_KEY_LOADING_TOTAL)) {
    app_state->loading_total = packet_get_integer(iter, MESSAGE_KEY_LOADING_TOTAL);
  }

  // Plugin data
  if (packet_contains_key(iter, MESSAGE_KEY_PLUGIN_NAME)) {
    PluginItem *plugin = &app_state->plugins[app_state->loading_index];
    snprintf(
      plugin->name,
      sizeof(plugin->name),
      "%s",
      packet_get_string(iter, MESSAGE_KEY_PLUGIN_NAME)
    );
    snprintf(
      plugin->summary,
      sizeof(plugin->summary),
      "%s",
      packet_get_string(iter, MESSAGE_KEY_PLUGIN_DESCRIPTION)
    );

    // Increment
    app_state->loading_index++;
    APP_LOG(
      APP_LOG_LEVEL_DEBUG,
      "Loaded item %d/%d: %s",
      app_state->loading_index,
      app_state->loading_total,
      plugin->name
    );
  }

  // Source/Action data

  loading_window_update();

  // If complete, push plugin_list_window
  if (app_state->loading_index >= app_state->loading_total) {
    // plugin_list_window_push();
    vibes_short_pulse();
  }
}

void comm_reset_progress() {
  AppState *app_state = data_get_app_state();

  app_state->loading_total = 0;
  app_state->loading_index = 0;
}

void comm_init() {
  app_message_open(1024, 128);
  app_message_register_inbox_received(inbox_received_handler);

  packet_init();
}

void comm_deinit() {}

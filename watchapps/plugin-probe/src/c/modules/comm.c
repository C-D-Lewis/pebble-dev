#include "comm.h"

void inbox_received_handler(DictionaryIterator *iter, void *context) {
  AppState *app_state = data_get_app_state();

  // Progress
  if (packet_contains_key(iter, MESSAGE_KEY_PLUGIN_TOTAL)) {
    app_state->plugin_total = packet_get_integer(iter, MESSAGE_KEY_PLUGIN_TOTAL);
  }
  if (packet_contains_key(iter, MESSAGE_KEY_SRC_ACT_TOTAL)) {
    app_state->src_act_total = packet_get_integer(iter, MESSAGE_KEY_SRC_ACT_TOTAL);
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
      plugin->description,
      sizeof(plugin->description),
      "%s",
      packet_get_string(iter, MESSAGE_KEY_PLUGIN_DESCRIPTION)
    );

    // Increment
    app_state->loading_index++;
    loading_window_update();

    // If complete, push plugin_list_window
    if (app_state->loading_index >= app_state->plugin_total) {
      plugins_window_push();
    }
  }

  // Source/Action data
  if (packet_contains_key(iter, MESSAGE_KEY_SRC_ACT_NAME)) {
    SourceActionItem *sai = &app_state->sources_actions[app_state->loading_index];

    snprintf(
      sai->name,
      sizeof(sai->name),
      "%s",
      packet_get_string(iter, MESSAGE_KEY_SRC_ACT_NAME)
    );
    sai->type = packet_get_integer(iter, MESSAGE_KEY_SRC_ACT_TYPE);
    snprintf(
      sai->description,
      sizeof(sai->description),
      "%s",
      packet_get_string(iter, MESSAGE_KEY_SRC_ACT_DESCRIPTION)
    );
    snprintf(
      sai->permissions,
      sizeof(sai->permissions),
      "%s",
      packet_get_string(iter, MESSAGE_KEY_SRC_ACT_PERMISSIONS)
    );
    snprintf(
      sai->plugin_uuid,
      sizeof(sai->plugin_uuid),
      "%s",
      packet_get_string(iter, MESSAGE_KEY_SRC_ACT_PLUGIN_UUID)
    );

    // Increment
    app_state->loading_index++;
    source_action_window_update();
  }

  // Test result
  if (packet_contains_key(iter, MESSAGE_KEY_TEST_RESULT_DATA)) {
    snprintf(
      app_state->test_result,
      sizeof(app_state->test_result),
      "%s",
      packet_get_string(iter, MESSAGE_KEY_TEST_RESULT_DATA)
    );

    result_window_update();
  }
}

void comm_init() {
  app_message_open(1024, 128);
  app_message_register_inbox_received(inbox_received_handler);

  packet_init();
}

void comm_deinit() {}

void comm_request_src_act(int index) {
  AppState *app_state = data_get_app_state();

  // Reset data that needs resetting for each set of sources/actions
  app_state->loading_index = 0;
  app_state->src_act_total = 0;
  for(int i = 0; i < app_state->src_act_total; i++) {
    app_state->sources_actions[i].permissions[0] = '\0';
  }

  // Request the sources and actions of this list item
  if (packet_begin()) {
    packet_put_integer(MESSAGE_KEY_LOAD_SRC_ACT, index);
    packet_send(NULL);
  }
}

void comm_request_test_source(char *name) {
  if (packet_begin()) {
    packet_put_string(MESSAGE_KEY_TEST_SRC_ACT_NAME, name);
    packet_send(NULL);
  }
}

void comm_request_test_action(char *plugin_uuid, char *name) {
  if (packet_begin()) {
    packet_put_string(MESSAGE_KEY_TEST_SRC_ACT_PLUGIN_UUID, plugin_uuid);
    packet_put_string(MESSAGE_KEY_TEST_SRC_ACT_NAME, name);
    packet_send(NULL);
  }
}

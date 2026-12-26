#include "comm.h"

static AppTimer *sync_timeout_timer = NULL;

static void packet_failed_handler() {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Packet failed");
}

static void inbox_received_handler(DictionaryIterator *iter, void *context) {
  AppState *app_state = data_get_app_state();
  APP_LOG(APP_LOG_LEVEL_DEBUG, "Size: %d", packet_get_size(iter));

  if (packet_contains_key(iter, MESSAGE_KEY_COMPAT_PROTOCOL_VERSION)) {
    app_state->compat_protocol_version = packet_get_integer(
      iter,
      MESSAGE_KEY_COMPAT_PROTOCOL_VERSION
    );
  }
  if (packet_contains_key(iter, MESSAGE_KEY_SYNC_TOGGLE_ORDER)) {
    snprintf(
      app_state->toggle_order,
      sizeof(app_state->toggle_order),
      packet_get_string(iter, MESSAGE_KEY_SYNC_TOGGLE_ORDER)
    );

    // Probably a toggle result
    vibes_short_pulse();
  }
  if (packet_contains_key(iter, MESSAGE_KEY_SYNC_DEVICE_NAME)) {
    snprintf(
      app_state->device_name,
      sizeof(app_state->device_name),
      packet_get_string(iter, MESSAGE_KEY_SYNC_DEVICE_NAME)
    );
  }
  if (packet_contains_key(iter, MESSAGE_KEY_SYNC_BATTERY_PERC)) {
    snprintf(
      app_state->battery_perc,
      sizeof(app_state->battery_perc),
      packet_get_string(iter, MESSAGE_KEY_SYNC_BATTERY_PERC)
    );
  }
  if (packet_contains_key(iter, MESSAGE_KEY_SYNC_FREE_SPACE)) {
    snprintf(
      app_state->free_space,
      sizeof(app_state->free_space),
      packet_get_string(iter, MESSAGE_KEY_SYNC_FREE_SPACE)
    );
  }
  if (packet_contains_key(iter, MESSAGE_KEY_SYNC_FREE_SPACE_PERC)) {
    snprintf(
      app_state->free_space_perc,
      sizeof(app_state->free_space_perc),
      packet_get_string(iter, MESSAGE_KEY_SYNC_FREE_SPACE_PERC)
    );
  }
  if (packet_contains_key(iter, MESSAGE_KEY_SYNC_NEXT_ALARM)) {
    snprintf(
      app_state->next_alarm,
      sizeof(app_state->next_alarm),
      packet_get_string(iter, MESSAGE_KEY_SYNC_NEXT_ALARM)
    );
  }
  if (packet_contains_key(iter, MESSAGE_KEY_SYNC_IS_CHARGING)) {
    app_state->is_charging = packet_get_integer(
      iter,
      MESSAGE_KEY_SYNC_IS_CHARGING
    ) == 1;
  }
  if (packet_contains_key(iter, MESSAGE_KEY_SYNC_CELL_STATE)) {
    snprintf(
      app_state->cell_state,
      sizeof(app_state->cell_state),
      packet_get_string(iter, MESSAGE_KEY_SYNC_CELL_STATE)
    );
  }

  // All data received, mark as synced
  app_state->sync_state = SyncStateSuccess;

  // Is it compatible?
  if (app_state->compat_protocol_version != COMPAT_PROTOCOL_VERSION) {
    app_state->sync_state = SyncStateOutOfDate;
  }

  if (sync_timeout_timer) {
    app_timer_cancel(sync_timeout_timer);
    sync_timeout_timer = NULL;
  }
  main_window_update();
}

static void inbox_dropped_handler(AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_ERROR, "Inbox dropped: %d", reason);
}

void comm_init() {
  app_message_open(COMM_INBOX_SIZE, COMM_OUTBOX_SIZE);
  app_message_register_inbox_received(inbox_received_handler);
  app_message_register_inbox_dropped(inbox_dropped_handler);

  packet_init();
}

void comm_deinit() {}

static void sync_timeout_handler(void *context) {
  AppState *app_state = data_get_app_state();

  APP_LOG(APP_LOG_LEVEL_ERROR, "Sync timeout");
  app_state->sync_state = SyncStateTimeout;
  main_window_update();
}

void comm_request_sync() {
#ifdef USE_TEST_DATA
  return;
#endif

  // Use timeout
  if (sync_timeout_timer) {
    app_timer_cancel(sync_timeout_timer);
  }
  sync_timeout_timer = app_timer_register(10000, sync_timeout_handler, NULL);

  // Sync current settings and states from Android
  if (packet_begin()) {
    packet_put_boolean(MESSAGE_KEY_SYNC_REQUEST, true);
    packet_send(packet_failed_handler);
  } else {
    APP_LOG(APP_LOG_LEVEL_ERROR, "packet_begin() failed");
  }
}

// Response should be entire new state
void comm_toggle(ToggleType type) {
  if (packet_begin()) {
    packet_put_integer(MESSAGE_KEY_TOGGLE_TYPE, type);
    packet_send(packet_failed_handler);
  } else {
    APP_LOG(APP_LOG_LEVEL_ERROR, "packet_begin() failed");
  }
}

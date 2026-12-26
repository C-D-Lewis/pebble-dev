#include "data.h"

static AppState s_app_state;

void data_init() {
  // Init AppState emphemeral fields - behavioral only sinc we have a splash screen
  s_app_state.sync_state = SyncStateInitial;
}

void data_deinit() {}

AppState* data_get_app_state() {
  return &s_app_state;
}

char data_get_toggle_state(int index) {
  if (index < 0 || index >= TogglesMax) return TOGGLE_STATE_OFF;

  // Get the state character for this toggle - 2nd of each pair
  return s_app_state.toggle_order[(index * TOGGLE_ITEM_LEN) + 1];
}

bool data_is_toggle_active(int index) {
  const char c = data_get_toggle_state(index);
  return c == TOGGLE_STATE_ON;
}

#ifdef USE_TEST_DATA
void data_use_test_data() {
  s_app_state.sync_state = SyncStateSuccess;
  // Set higher than COMPAT_PROTOCOL_VERSION to simulate incompatability
  s_app_state.compat_protocol_version = COMPAT_PROTOCOL_VERSION;

  snprintf(
    s_app_state.toggle_order,
    sizeof(s_app_state.toggle_order),
    // Find Phone, ...
    "0014"
  );
  snprintf(
    s_app_state.device_name,
    sizeof(s_app_state.device_name),
    "Pixel 9a"
  );
  snprintf(
    s_app_state.battery_perc,
    sizeof(s_app_state.battery_perc),
    "89"
  );
  snprintf(
    s_app_state.free_space,
    sizeof(s_app_state.free_space),
    "117.4 GB"
  );
  snprintf(
    s_app_state.free_space_perc,
    sizeof(s_app_state.free_space_perc),
    "76"
  );
  snprintf(
    s_app_state.next_alarm,
    sizeof(s_app_state.next_alarm),
    "Wed 08:00"
  );
  s_app_state.is_charging = true;
  snprintf(
    s_app_state.cell_state,
    sizeof(s_app_state.cell_state),
    "4G"
  );
}
#endif

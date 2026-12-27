#include "data.h"

static AppState s_app_state;

void data_init() {
  s_app_state.loading_total = 0;
  s_app_state.loading_index = 0;
}

void data_deinit() {}

AppState* data_get_app_state() {
  return &s_app_state;
}

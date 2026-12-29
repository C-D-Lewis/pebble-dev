#include "data.h"

static AppState s_app_state;

void data_init() {}

void data_deinit() {}

AppState* data_get_app_state() {
  return &s_app_state;
}

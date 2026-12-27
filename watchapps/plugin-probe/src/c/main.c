#include <pebble.h>

#include "config.h"

#include "modules/comm.h"
#include "modules/data.h"
#include "modules/scalable.h"

#include "windows/loading_window.h"

static void init() {
  data_init();
  comm_init();
  scalable_init();

  loading_window_push();
}

static void deinit() {}

int main() {
  init();
  app_event_loop();
  deinit();
}

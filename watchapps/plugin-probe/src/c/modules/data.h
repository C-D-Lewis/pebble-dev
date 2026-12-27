#pragma once

#include <pebble.h>

#include "../config.h"

#define DATA_SRC_ACT_TYPE_SOURCE "SOURCE"
#define DATA_SRC_ACT_TYPE_ACTION "ACTION"

typedef struct {
  char name[32];
  char summary[32];
} PluginItem;

typedef struct {
  char name[32];
  char type[16];  // SOURCE or ACTION
  char description[32];
} SourceActionItem;

typedef struct {
  // Transfer state (used for both transfers)
  int loading_total;
  int loading_index;
  // Loaded plugins
  PluginItem plugins[32];
  // Loaded sources and actions
  SourceActionItem sources_actions[64];
  // Text formatted in JS of source or action test result
  char test_result[256];
} AppState;

void data_init();
void data_deinit();

AppState* data_get_app_state();

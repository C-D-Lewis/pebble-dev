#pragma once

#include <pebble.h>

#include "../config.h"

typedef enum {
  SourceActionTypeSource,
  SourceActionTypeAction
} SourceActionType;

typedef enum {
  LoadingTypePlugins,
  LoadingTypeSourcesActions
} LoadingType;

typedef struct {
  char name[32];
  char description[32];
} PluginItem;

typedef struct {
  char name[32];
  int type;
  char description[32];
  char permissions[64];
  char plugin_uuid[32];
} SourceActionItem;

typedef struct {
  // Transfer state (used for both transfers)
  int loading_index;
  int plugin_total;
  int src_act_total;

  // Loaded plugins
  PluginItem plugins[32];
  // Loaded sources and actions
  SourceActionItem sources_actions[64];
  // Text formatted in JS of source or action test result
  char test_result[512];
} AppState;

void data_init();
void data_deinit();

AppState* data_get_app_state();

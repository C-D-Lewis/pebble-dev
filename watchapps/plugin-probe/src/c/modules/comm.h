#pragma once

#include <pebble.h>
#include <pebble-packet/pebble-packet.h>

#include "data.h"

#include "../windows/loading_window.h"
#include "../windows/plugins_window.h"
#include "../windows/source_action_window.h"
#include "../windows/result_window.h"

void comm_init();

void comm_deinit();

void comm_request_src_act(int index);

void comm_request_test_source(char *name);

void comm_request_test_action(char *plugin_uuid, char *name);

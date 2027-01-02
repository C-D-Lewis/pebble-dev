#include "source_action_window.h"

// TODO: DRY this window after hackathon

#define TITLE_H scl_y(110)

static Window *s_window;
static Layer *s_title_layer;
static MenuLayer *s_menu_layer;

static void title_layer_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);

  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, GRect(0, TITLE_H, bounds.size.w, 2), 0, GCornerNone);

  graphics_context_set_text_color(ctx, GColorBlack);
  graphics_draw_text(
    ctx,
    "Sources/Actions",
    scl_get_font(SFI_Title),
    GRect(0, scl_y_pp({.o = -25, .g = 1}), bounds.size.w, 100),
    GTextOverflowModeWordWrap,
    GTextAlignmentCenter,
    NULL
  );
}

static uint16_t get_num_rows_callback(MenuLayer *menu_layer, uint16_t section_index, void *context) {
  AppState *app_state = data_get_app_state();

  const int num = app_state->src_act_total;
  return num == 0 ? 1 : num;
}

static void draw_row_callback(GContext *ctx, Layer *cell_layer, MenuIndex *cell_index, void *context) {
  AppState *app_state = data_get_app_state();
  SourceActionItem *sai = &app_state->sources_actions[cell_index->row];

  // Loading state
  const int num = app_state->src_act_total;
  if (num == 0) {
    util_menu_draw(ctx, "Loading...", "...", NULL);
    return;
  }

  util_menu_draw(ctx, sai->name, sai->description, sai->permissions);
}

static int16_t get_cell_height_callback(struct MenuLayer *menu_layer, MenuIndex *cell_index, void *context) {
  AppState *app_state = data_get_app_state();
  SourceActionItem *sai = &app_state->sources_actions[cell_index->row];

  return strlen(sai->permissions) > 0 ? scl_y(330) : scl_y(230);
}

static void select_callback(struct MenuLayer *menu_layer, MenuIndex *cell_index, void *context) {
  AppState *app_state = data_get_app_state();
  SourceActionItem *sai = &app_state->sources_actions[cell_index->row];

  // Go to results
  result_window_push();

  // Call source or action and go to result window
  // Source requires category/item, action requires UUID & action name
  if (sai->type == SourceActionTypeSource) {
    comm_request_test_source(sai->name);
  } else {
    // Actions
    comm_request_test_action(sai->plugin_uuid, sai->name);
  }
}

static void window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_title_layer = layer_create(bounds);
  layer_set_update_proc(s_title_layer, title_layer_update_proc);
  layer_add_child(window_layer, s_title_layer);

  s_menu_layer = menu_layer_create(grect_inset(bounds, GEdgeInsets(TITLE_H + 2, 0, 0, 0)));
  menu_layer_set_click_config_onto_window(s_menu_layer, window);
  menu_layer_set_callbacks(s_menu_layer, NULL, (MenuLayerCallbacks) {
    .get_num_rows = (MenuLayerGetNumberOfRowsInSectionsCallback)get_num_rows_callback,
    .draw_row = (MenuLayerDrawRowCallback)draw_row_callback,
    .get_cell_height = (MenuLayerGetCellHeightCallback)get_cell_height_callback,
    .select_click = (MenuLayerSelectCallback)select_callback,
  });
  layer_add_child(window_layer, menu_layer_get_layer(s_menu_layer));
}

static void window_unload(Window *window) {
  layer_destroy(s_title_layer);
  menu_layer_destroy(s_menu_layer);

  window_destroy(window);
  s_window = NULL;
}

void source_action_window_push() {
  if (!s_window) {
    s_window = window_create();
    window_set_window_handlers(s_window, (WindowHandlers) {
      .load = window_load,
      .unload = window_unload,
    });
  }
  window_stack_push(s_window, true);
}

void source_action_window_update() {
  menu_layer_reload_data(s_menu_layer);
}

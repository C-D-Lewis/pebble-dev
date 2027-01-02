#include "plugins_window.h"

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
    "Plugins",
    scl_get_font(SFI_Title),
    GRect(0, scl_y_pp({.o = -25, .g = -10}), bounds.size.w, 100),
    GTextOverflowModeWordWrap,
    GTextAlignmentCenter,
    NULL
  );
}

static uint16_t get_num_rows_callback(MenuLayer *menu_layer, uint16_t section_index, void *context) {
  AppState *app_state = data_get_app_state();

  const int num = app_state->plugin_total;
  return num == 0 ? 1 : num;
}

static void draw_row_callback(GContext *ctx, Layer *cell_layer, MenuIndex *cell_index, void *context) {
  AppState *app_state = data_get_app_state();
  PluginItem *plugin = &app_state->plugins[cell_index->row];

  // Loading state
  const int num = app_state->plugin_total;
  if (num == 0) {
    util_menu_draw(ctx, "Loading...", "...", NULL);
    return;
  }

  util_menu_draw(ctx, plugin->name, plugin->description, NULL);
}

static int16_t get_cell_height_callback(struct MenuLayer *menu_layer, MenuIndex *cell_index, void *context) {
  return scl_y(225);
}

static void select_callback(struct MenuLayer *menu_layer, MenuIndex *cell_index, void *context) {
  AppState *app_state = data_get_app_state();

  // Now we are loading sources and actions
  source_action_window_push();
  comm_request_src_act(cell_index->row);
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
  window_stack_pop_all(true);
}

void plugins_window_push() {
  if (!s_window) {
    s_window = window_create();
    window_set_window_handlers(s_window, (WindowHandlers) {
      .load = window_load,
      .unload = window_unload,
    });
  }
  window_stack_push(s_window, true);
}

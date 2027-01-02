#include "result_window.h"

// TODO: DRY this window after hackathon

#define TITLE_H scl_y(110)

static Window *s_window;
static Layer *s_title_layer;
static TextLayer *s_result_layer;

static void title_layer_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);

  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, GRect(0, TITLE_H, bounds.size.w, 2), 0, GCornerNone);

  graphics_context_set_text_color(ctx, GColorBlack);
  graphics_draw_text(
    ctx,
    "Test Result",
    scl_get_font(SFI_Title),
    GRect(0, scl_y_pp({.o = -25, .g = 1}), bounds.size.w, 100),
    GTextOverflowModeWordWrap,
    GTextAlignmentCenter,
    NULL
  );
}

static void window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_title_layer = layer_create(bounds);
  layer_set_update_proc(s_title_layer, title_layer_update_proc);
  layer_add_child(window_layer, s_title_layer);

  s_result_layer = text_layer_create(bounds);
  text_layer_set_font(s_result_layer, scl_get_font(SFI_Body));
  text_layer_set_text(s_result_layer, "Loading...");
  layer_add_child(window_layer, text_layer_get_layer(s_result_layer));
}

static void window_unload(Window *window) {
  layer_destroy(s_title_layer);
  text_layer_destroy(s_result_layer);

  window_destroy(window);
  s_window = NULL;
}

void result_window_push() {
  if (!s_window) {
    s_window = window_create();
    window_set_window_handlers(s_window, (WindowHandlers) {
      .load = window_load,
      .unload = window_unload,
    });
  }
  window_stack_push(s_window, true);
}

void result_window_update() {
  AppState *app_state = data_get_app_state();

  text_layer_set_text(s_result_layer, app_state->test_result);
}
